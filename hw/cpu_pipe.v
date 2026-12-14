// Minimal 2-stage pipeline for a subset of FSA-1: NOP, HALT, LI, ADD, TADD, BRA, BZ.
// Register file is 8 x 18 bits so the ternary lane fits. This is a subset core.
// The software VM is the architectural reference.
`timescale 1ns/1ps

module cpu_pipe(
    input  wire clk,
    input  wire rst,
    output reg  halted,
    output wire [17:0] r0
);
    reg [15:0] mem [0:31];
    reg [17:0] rf [0:7];
    reg [4:0] pc;
    reg valid;
    reg [15:0] ir;
    integer i;
    assign r0 = rf[0];

    function signed [15:0] dec9;
        input [17:0] bits;
        integer k, p, t;
        begin
            dec9 = 0; p = 1;
            for (k = 0; k < 9; k = k + 1) begin
                case (bits[2*k +: 2])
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
        integer k, r, x;
        begin
            enc9 = 0; x = v;
            for (k = 0; k < 9; k = k + 1) begin
                r = x % 3;
                if (r < 0) r = r + 3;
                x = x - r;
                if (r == 2) begin r = -1; x = x + 3; end
                x = x / 3;
                if (r == 1) enc9[2*k +: 2] = 2'b01;
                else if (r == -1) enc9[2*k +: 2] = 2'b10;
            end
        end
    endfunction

    wire [17:0] tsum;
    trit9_comb talu(.a(rf[ir[6:4]]), .b(rf[ir[2:0]]), .y(tsum));

    initial begin
        // LI r0, #2 ; LI r1, #3 ; ADD r2, r0, r1 ; TADD r3, r0, r1 ; HALT
        mem[0] = 16'b010010_000_000_0010; // LI r0 imm 2
        mem[1] = 16'b010010_001_000_0011; // LI r1 imm 3
        mem[2] = 16'b001010_010_000_0001; // ADD r2, r0, r1
        mem[3] = 16'b011000_011_000_0001; // TADD r3, r0, r1
        mem[4] = 16'b000001_000_000_0000; // HALT
        for (i = 5; i < 32; i = i + 1) mem[i] = 16'b0;
    end

    always @(posedge clk) begin
        if (rst) begin
            pc <= 0;
            valid <= 0;
            halted <= 0;
            ir <= 0;
            for (i = 0; i < 8; i = i + 1) rf[i] <= 0;
        end else if (!halted) begin
            // execute previously fetched instruction
            if (valid) begin
                case (ir[15:10])
                    6'b000000: begin end // NOP
                    6'b000001: halted <= 1;
                    6'b010010: rf[ir[9:7]] <= {{14{ir[3]}}, ir[3:0]}; // LI sign-extended nibble, no latch in this subset
                    6'b001010: rf[ir[9:7]] <= rf[ir[6:4]] + rf[ir[2:0]];
                    6'b011000: rf[ir[9:7]] <= tsum;
                    default: begin end
                endcase
            end
            ir <= mem[pc];
            valid <= 1;
            pc <= pc + 1;
        end
    end
endmodule
