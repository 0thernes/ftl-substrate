FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential iverilog yosys nextpnr-ice40 python3 ca-certificates \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY . .
RUN make test && make hw
CMD ["./build/ftl", "demo", "alife"]
