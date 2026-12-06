# Makefile
# See https://docs.cocotb.org/en/stable/quickstart.html for more info

# defaults
SIM ?= icarus
WAVES ?= 1
TOPLEVEL_LANG ?= verilog
SRC_DIR = $(PWD)/../src
PROJECT_SOURCES = project.v pwm.v music.v sample.v display.sv vga.sv timing.sv latch_reg.v

ifneq ($(GATES),yes)

# RTL simulation:
SIM_BUILD				= sim_build/rtl
VERILOG_SOURCES += $(addprefix $(SRC_DIR)/,$(PROJECT_SOURCES))
COMPILE_ARGS 		+= -I$(SRC_DIR)
COMPILE_ARGS    += -DSIM
# flip-flops in place of the latch registers, as the chip is built (LATCHES=yes: the latches)
ifneq ($(LATCHES),yes)
COMPILE_ARGS    += -DCANON_FLOPS
endif

else

# Gate level simulation:
SIM_BUILD				?= sim_build/gl
COMPILE_ARGS    += -DGL_TEST
COMPILE_ARGS    += -DFUNCTIONAL
COMPILE_ARGS    += -DUSE_POWER_PINS
COMPILE_ARGS    += -DSIM
COMPILE_ARGS    += -DUNIT_DELAY=\#1
# The cell library with flip-flops that power up at a random 0 or 1 (gl_cells.py;
# FFINV=yes: the opposite values): the library's own start as X, and the registers
# that are loaded, not reset, then stay X in the simulation
SC = $(PDK_ROOT)/gf180mcuD/libs.ref/gf180mcu_fd_sc_mcu9t5v0/verilog
ifeq ($(FFINV),yes)
COMPILE_ARGS    += -DFF_INVERT
endif
$(shell python3 $(PWD)/gl_cells.py $(SC)/gf180mcu_fd_sc_mcu9t5v0.v $(PWD)/gl_cells_lib.v > /dev/null)
VERILOG_SOURCES += $(PWD)/gl_timescale.v
VERILOG_SOURCES += $(SC)/primitives.v
VERILOG_SOURCES += $(PWD)/gl_cells_lib.v
VERILOG_SOURCES += $(PWD)/gl_timescale.v

# this gets copied in by the GDS action workflow
GL_NETLIST ?= $(PWD)/gate_level_netlist.v
VERILOG_SOURCES += $(GL_NETLIST)

endif

# Include the testbench sources:
VERILOG_SOURCES += $(PWD)/tb.v
TOPLEVEL = tb

# MODULE is the basename of the Python test file
MODULE = test

# include cocotb's make rules to take care of the simulator setup
include $(shell cocotb-config --makefiles)/Makefile.sim
