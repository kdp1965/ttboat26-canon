# Harden the canon on this machine with LibreLane.
#
#   make harden TAG=h1 [OVERLAY=trial.json] [TO=OpenROAD.GlobalRouting]
#   make synth  TAG=s1          synthesis only: runs/s1/*-yosys-synthesis/reports/stat.rpt
#   make status RUN=runs/h1
#
# LibreLane and the tools come from the dev shell of a LibreLane checkout
# (LIBRELANE, 3.0 or newer), the PDK from PDK_ROOT.  Results: runs/<tag>/final/.
LIBRELANE ?= $(HOME)/projects/tiny_tapeout/librelane
# PDK_ROOT/gf180mcuD has to be a PDK version with LibreLane's files for the
# 9-track cells (e8daeda7 has; LibreLane's own pinned version has them for the
# 7-track cells only), hence --manual-pdk
export PDK_ROOT ?= $(HOME)/projects/fossi
TAG ?= $(shell date +%Y%m%d-%H%M%S)
TO ?=
OVERLAY ?=
CONF = $(if $(OVERLAY),--overlay=$(OVERLAY),)
FLOW = librelane --pdk-root $(PDK_ROOT) --pdk gf180mcuD --manual-pdk --hide-progress-bar --run-tag $(TAG)

ifeq ($(IN_NIX_SHELL),)
NIX_RUN = nix-shell $(LIBRELANE)/shell.nix --run
else
NIX_RUN = sh -c
endif

harden:
	$(NIX_RUN) "python3 configure.py $(CONF) && $(FLOW) $(if $(TO),--to $(TO),) config_merged.json"

synth:
	$(NIX_RUN) "python3 configure.py $(CONF) && $(FLOW) --to Yosys.Synthesis config_merged.json"

RUN ?=
status:
	python3 status.py $(RUN)

# Copy a run's GDS, LEF and powered netlist to ../local_build/, which is what
# the gds workflow publishes and prechecks:  make promote RUN=runs/w4
TOP = tt_um_MichaelBell_canon
promote:
	@test -f $(RUN)/final/gds/$(TOP).gds || (echo "no final GDS in '$(RUN)'"; exit 1)
	mkdir -p ../local_build/gds ../local_build/lef ../local_build/pnl
	cp $(RUN)/final/gds/$(TOP).gds ../local_build/gds/
	cp $(RUN)/final/lef/$(TOP).lef ../local_build/lef/
	cp $(RUN)/final/pnl/$(TOP).pnl.v ../local_build/pnl/

.PHONY: harden synth status promote
