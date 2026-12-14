#include "fsa.h"
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET sock_t;
#define SOCK_BAD INVALID_SOCKET
static void sock_startup(void) { WSADATA w; WSAStartup(MAKEWORD(2, 2), &w); }
static void sock_close(sock_t s) { closesocket(s); }
#else
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int sock_t;
#define SOCK_BAD (-1)
static void sock_startup(void) {}
static void sock_close(sock_t s) { close(s); }
#endif

static int read_file(const char *path, uint8_t **out, size_t *n) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > 20000000) { fclose(fp); return -1; }
    uint8_t *b = (uint8_t *)malloc((size_t)sz + 1);
    if (!b) { fclose(fp); return -1; }
    size_t rd = fread(b, 1, (size_t)sz, fp);
    fclose(fp);
    b[rd] = 0;
    *out = b;
    *n = rd;
    return 0;
}

static int safe_path(const char *url, char *out, int cap) {
    if (!url || url[0] != '/' || strstr(url, "..")) return -1;
    const char *rel = url + 1;
    const char *root = 0;
    if (url[1] == 0 || strcmp(url, "/") == 0) {
        snprintf(out, (size_t)cap, "viewer/index.html");
        return 0;
    }
    if (strncmp(rel, "viewer/", 7) == 0) root = rel;
    else if (strncmp(rel, "docs/", 5) == 0) root = rel;
    else if (strncmp(rel, "third_party/", 12) == 0) root = rel;
    else return -1;
    snprintf(out, (size_t)cap, "%s", root);
    return 0;
}

static const char *mime(const char *path) {
    const char *dot = strrchr(path, '.');
    if (!dot) return "application/octet-stream";
    if (strcmp(dot, ".html") == 0) return "text/html; charset=utf-8";
    if (strcmp(dot, ".js") == 0) return "text/javascript; charset=utf-8";
    if (strcmp(dot, ".css") == 0) return "text/css; charset=utf-8";
    if (strcmp(dot, ".json") == 0 || strcmp(dot, ".ndjson") == 0) return "application/json";
    if (strcmp(dot, ".csv") == 0 || strcmp(dot, ".md") == 0) return "text/plain; charset=utf-8";
    if (strcmp(dot, ".ttf") == 0) return "font/ttf";
    return "application/octet-stream";
}

static void send_bytes(sock_t fd, const char *status, const char *type, const void *body, size_t n) {
    char hdr[256];
    int h = snprintf(hdr, sizeof hdr,
                     "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\n"
                     "Cache-Control: no-store\r\nAccess-Control-Allow-Origin: *\r\n"
                     "Connection: close\r\n\r\n",
                     status, type, n);
    if (h > 0) {
#if defined(_WIN32)
        send(fd, hdr, h, 0);
        send(fd, (const char *)body, (int)n, 0);
#else
        (void)!write(fd, hdr, (size_t)h);
        (void)!write(fd, body, n);
#endif
    }
}

int fsa_serve(int argc, char **argv) {
    int port = 8765;
    int live = 0;
    uint32_t seed = 11;
    const char *replay = 0;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--live") == 0) live = 1;
        else if (strcmp(argv[i], "--port") == 0 && i + 1 < argc) port = atoi(argv[++i]);
        else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = (uint32_t)strtoul(argv[++i], 0, 10);
        else if (strcmp(argv[i], "--replay") == 0 && i + 1 < argc) replay = argv[++i];
    }
    sock_startup();
    sock_t srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv == SOCK_BAD) return 1;
    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof opt);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(0x7f000001);
    addr.sin_port = htons((uint16_t)port);
    if (bind(srv, (struct sockaddr *)&addr, sizeof addr) != 0) { sock_close(srv); return 1; }
    listen(srv, 8);
    fprintf(stdout, "serve http://127.0.0.1:%d\n", port);
    fflush(stdout);
    FsaSoup soup;
    int have = 0;
    if (live) {
        FsaSoupCfg cfg;
        fsa_soup_cfg_default(&cfg);
        cfg.seed = seed;
        cfg.n = 10;
        cfg.selection = 1;
        if (fsa_soup_init(&soup, &cfg) == 0) have = 1;
    }
    for (;;) {
        sock_t fd = accept(srv, 0, 0);
        if (fd == SOCK_BAD) continue;
        char req[2048];
        memset(req, 0, sizeof req);
#if defined(_WIN32)
        int nr = recv(fd, req, (int)sizeof req - 1, 0);
#else
        ssize_t nr = read(fd, req, sizeof req - 1);
#endif
        if (nr <= 0) { sock_close(fd); continue; }
        char *sp = strchr(req, ' ');
        char *sp2 = sp ? strchr(sp + 1, ' ') : 0;
        if (!sp || !sp2) { sock_close(fd); continue; }
        *sp2 = 0;
        char *url = sp + 1;
        char *q = strchr(url, '?');
        if (q) *q = 0;
        if (strcmp(url, "/api/frame") == 0) {
            if (have) fsa_soup_tick(&soup);
            char *js = 0;
            size_t jn = 0;
            FILE *mem = tmpfile();
            if (have && mem) {
                fsa_soup_write_json(&soup, mem);
                fflush(mem);
                fseek(mem, 0, SEEK_END);
                long sz = ftell(mem);
                fseek(mem, 0, SEEK_SET);
                if (sz > 0) {
                    js = (char *)malloc((size_t)sz);
                    if (js) jn = fread(js, 1, (size_t)sz, mem);
                }
                fclose(mem);
            }
            if (!js) { const char *e = "{\"error\":\"no world\"}\n"; send_bytes(fd, "404 Not Found", "application/json", e, strlen(e)); }
            else { send_bytes(fd, "200 OK", "application/json", js, jn); free(js); }
        } else if (strcmp(url, "/api/replay") == 0 && replay) {
            uint8_t *b = 0; size_t n = 0;
            if (read_file(replay, &b, &n) == 0) send_bytes(fd, "200 OK", "application/x-ndjson", b, n);
            else { const char *e = "missing replay\n"; send_bytes(fd, "404 Not Found", "text/plain", e, strlen(e)); }
            free(b);
        } else {
            char path[512];
            if (safe_path(url, path, (int)sizeof path) != 0) {
                const char *e = "not found\n";
                send_bytes(fd, "404 Not Found", "text/plain", e, strlen(e));
            } else {
                uint8_t *b = 0; size_t n = 0;
                if (read_file(path, &b, &n) == 0) send_bytes(fd, "200 OK", mime(path), b, n);
                else { const char *e = "missing\n"; send_bytes(fd, "404 Not Found", "text/plain", e, strlen(e)); }
                free(b);
            }
        }
        sock_close(fd);
    }
}
