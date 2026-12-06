`default_nettype none

// A wrapper to use a latch as a register
// Note no reset - reset using data
module latch_reg #(
    parameter WIDTH=8
) (
    input wire clk,

    input wire wen,                 // Write enable
    input wire [WIDTH-1:0] data_in, // Data to write during second half of clock when wen is high

    output wire [WIDTH-1:0] data_out
);

`ifdef CANON_FLOPS
    // Flip-flops, not latches: the data is taken at the end of the clock
    // and every path has the whole clock (the ICE40 builds do the same)
    reg [WIDTH-1:0] state;
    always @(posedge clk) begin
        if (wen) state <= data_in;
    end

    assign data_out = state;

`elsif SIM
    reg [WIDTH-1:0] state;
    always @(clk or wen or data_in) begin
        if (!clk && wen) state <= data_in;
    end

    assign data_out = state;

`elsif ICE40
    reg [WIDTH-1:0] state;
    always @(posedge clk) begin
        if (wen) state <= data_in;
    end

    assign data_out = state;

`else
    wire clk_b;
    wire gated_clk;

    // The gf180mcu 9-track cells: the latches are open while the clock is
    // low and their word's write enable (taken in the first half) is high.
    // Lint for the PDK cells expects power pins, so disable the warning
    /* verilator lint_off PINMISSING */
    gf180mcu_fd_sc_mcu9t5v0__clkinv_1 CLKINV(.ZN(clk_b), .I(clk));
    gf180mcu_fd_sc_mcu9t5v0__icgtp_4 CG( .CLK(clk_b), .Q(gated_clk), .E(wen), .TE(1'b0) );

    genvar i;
    generate
        for (i = 0; i < WIDTH; i = i+1) begin
            gf180mcu_fd_sc_mcu9t5v0__latq_1 state (.Q(data_out[i]), .D(data_in[i]), .E(gated_clk) );
        end
    endgenerate
    /* verilator lint_on PINMISSING */
`endif

endmodule
