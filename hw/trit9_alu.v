// 9-trit balanced adder. Trit encoding: 01=+1, 10=-1, 00=0, 11=0.
// Sum and carry follow s = 3*cout + sout with sout, cout in {-1,0,+1}.
`timescale 1ns/1ps

module trit_fa(
    input  wire [1:0] a,
    input  wire [1:0] b,
    input  wire [1:0] cin,
    output wire [1:0] s,
    output wire [1:0] cout
);
    function signed [2:0] dec;
        input [1:0] t;
        begin
            case (t)
                2'b01: dec = 3'sd1;
                2'b10: dec = -3'sd1;
                default: dec = 3'sd0;
            endcase
        end
    endfunction
    function [1:0] enc;
        input signed [2:0] v;
        begin
            if (v == 1) enc = 2'b01;
            else if (v == -1) enc = 2'b10;
            else enc = 2'b00;
        end
    endfunction
    reg signed [3:0] total;
    reg signed [2:0] cs, cc;
    always @* begin
        total = dec(a) + dec(b) + dec(cin);
        if (total >= 2) begin
            cc = 1;
            cs = total - 3;
        end else if (total <= -2) begin
            cc = -1;
            cs = total + 3;
        end else begin
            cc = 0;
            cs = total[2:0];
        end
    end
    assign s = enc(cs);
    assign cout = enc(cc);
endmodule

module trit9_comb(
    input  wire [17:0] a,
    input  wire [17:0] b,
    output wire [17:0] y
);
    wire [1:0] c0, c1, c2, c3, c4, c5, c6, c7, c8, c9;
    assign c0 = 2'b00;
    trit_fa u0(.a(a[1:0]),   .b(b[1:0]),   .cin(c0), .s(y[1:0]),   .cout(c1));
    trit_fa u1(.a(a[3:2]),   .b(b[3:2]),   .cin(c1), .s(y[3:2]),   .cout(c2));
    trit_fa u2(.a(a[5:4]),   .b(b[5:4]),   .cin(c2), .s(y[5:4]),   .cout(c3));
    trit_fa u3(.a(a[7:6]),   .b(b[7:6]),   .cin(c3), .s(y[7:6]),   .cout(c4));
    trit_fa u4(.a(a[9:8]),   .b(b[9:8]),   .cin(c4), .s(y[9:8]),   .cout(c5));
    trit_fa u5(.a(a[11:10]), .b(b[11:10]), .cin(c5), .s(y[11:10]), .cout(c6));
    trit_fa u6(.a(a[13:12]), .b(b[13:12]), .cin(c6), .s(y[13:12]), .cout(c7));
    trit_fa u7(.a(a[15:14]), .b(b[15:14]), .cin(c7), .s(y[15:14]), .cout(c8));
    trit_fa u8(.a(a[17:16]), .b(b[17:16]), .cin(c8), .s(y[17:16]), .cout(c9));
endmodule

// Input and output registers so the timed path is register-to-register.
module trit9_add(
    input  wire clk,
    input  wire [17:0] a,
    input  wire [17:0] b,
    output reg  [17:0] y
);
    reg [17:0] ar, br;
    wire [17:0] sum;
    trit9_comb u(.a(ar), .b(br), .y(sum));
    always @(posedge clk) begin
        ar <= a;
        br <= b;
        y <= sum;
    end
endmodule
