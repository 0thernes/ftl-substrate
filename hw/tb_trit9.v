`timescale 1ns/1ps
module tb_trit9;
    reg clk = 0;
    reg [17:0] a, b;
    wire [17:0] y;
    trit9_add dut(.clk(clk), .a(a), .b(b), .y(y));
    always #5 clk = ~clk;

    function signed [15:0] dec9;
        input [17:0] bits;
        integer i, p, t;
        begin
            dec9 = 0;
            p = 1;
            for (i = 0; i < 9; i = i + 1) begin
                case (bits[2*i +: 2])
                    2'b01: t = 1;
                    2'b10: t = -1;
                    default: t = 0;
                endcase
                dec9 = dec9 + t * p;
                p = p * 3;
            end
        end
    endfunction

    function [17:0] enc9;
        input signed [15:0] v;
        integer i, r, x;
        begin
            enc9 = 0;
            x = v;
            for (i = 0; i < 9; i = i + 1) begin
                r = x % 3;
                if (r < 0) r = r + 3;
                x = x - r;
                if (r == 2) begin
                    r = -1;
                    x = x + 3;
                end
                x = x / 3;
                if (r == 1) enc9[2*i +: 2] = 2'b01;
                else if (r == -1) enc9[2*i +: 2] = 2'b10;
                else enc9[2*i +: 2] = 2'b00;
            end
        end
    endfunction

    integer ia, ib, exp;
    initial begin
        a = 0; b = 0;
        @(posedge clk); @(posedge clk);
        // 1+1 = 2
        a = enc9(1); b = enc9(1);
        @(posedge clk); @(posedge clk); @(posedge clk);
        if (dec9(y) !== 2) begin $display("FAIL 1+1 -> %0d", dec9(y)); $fatal(1); end
        // 13 + -7 = 6
        a = enc9(13); b = enc9(-7);
        @(posedge clk); @(posedge clk); @(posedge clk);
        if (dec9(y) !== 6) begin $display("FAIL 13-7 -> %0d", dec9(y)); $fatal(1); end
        // a few random-ish pairs inside the 9-trit range
        for (ia = -40; ia <= 40; ia = ia + 7) begin
            for (ib = -40; ib <= 40; ib = ib + 9) begin
                a = enc9(ia); b = enc9(ib);
                exp = ia + ib;
                @(posedge clk); @(posedge clk); @(posedge clk);
                if (dec9(y) !== exp) begin
                    $display("FAIL %0d+%0d -> %0d", ia, ib, dec9(y));
                    $fatal(1);
                end
            end
        end
        $display("trit9 alu ok");
        $finish;
    end
endmodule
