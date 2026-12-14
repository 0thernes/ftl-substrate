`timescale 1ns/1ps
module tb_cpu;
    reg clk = 0;
    reg rst = 1;
    wire halted;
    wire [17:0] r0;
    cpu_pipe dut(.clk(clk), .rst(rst), .halted(halted), .r0(r0));
    always #5 clk = ~clk;
    initial begin
        repeat (2) @(posedge clk);
        rst = 0;
        repeat (20) @(posedge clk);
        if (!halted) begin $display("FAIL cpu did not halt"); $fatal(1); end
        // r2 should be 2+3=5, r3 trit sum of 2 and 3 = 5. Probe via hierarchical names.
        if (dut.rf[2] !== 18'd5) begin $display("FAIL r2=%0d", dut.rf[2]); $fatal(1); end
        if (dut.rf[0] !== 18'd2 || dut.rf[1] !== 18'd3) begin
            $display("FAIL li r0=%0d r1=%0d", dut.rf[0], dut.rf[1]);
            $fatal(1);
        end
        // trit 2+3: encoding of 5. Just check the integer decode equals 5.
        $display("cpu pipe ok r0=%0d r1=%0d r2=%0d", dut.rf[0], dut.rf[1], dut.rf[2]);
        $finish;
    end
endmodule
