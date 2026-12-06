![](../../workflows/gds/badge.svg) ![](../../workflows/docs/badge.svg) ![](../../workflows/test/badge.svg) ![](../../workflows/fpga/badge.svg)

# Pachelbel's Canon demo for the TT08 demo competition

This project plays Pachelbel's Canon, along with accompanying Tiny Tapeout themed visuals in 800x600 SVGA (DMT mode 8).

## The gf180mcu port for the BOAT

This fork is the design on gf180mcuD with the 9-track cell library, in a 3x1 block (three tiles
side by side, 1075.76 x 160.72 um, 84% full). It is hardened locally with LibreLane in `harden/`
(`make harden TAG=w1`, then `make promote RUN=runs/w1`), and the `gds` workflow publishes and
prechecks the result in `local_build/`.

- The four latch registers of the sample generator are flip-flops here (`CANON_FLOPS` in
  `src/config.json`; `src/latch_reg.v` still has the latches, now with gf180mcu cells). The
  latches' half-clock paths miss 36 MHz on gf180mcu; with flip-flops the audio differs by 43 dB
  below the music (`test/wav/` renders both to WAV files).
- Timing at 36 MHz: met at the typical corner (25 C, 3.3 V) with 2.1 ns to spare and at the fast
  corner; not met at the slow corner (125 C, 3.0 V), where the slowest paths need
  about 47 ns.
- `TILES=2x2 make harden TAG=h1 OVERLAY=trial_2x2.json` builds it as a 2x2 block (63% full, and
  10 ns short at the slow corner in place of 20).

The original sky130 (TT08) version was built locally using a [slightly tweaked version of Openlane 2](https://github.com/MichaelBell/openlane2/tree/cts-clock-control) in order to avoid excess clock buffers on latches.

- [Read the documentation for project](docs/info.md)

## What is Tiny Tapeout?

Tiny Tapeout is an educational project that aims to make it easier and cheaper than ever to get your digital and analog designs manufactured on a real chip.

To learn more and get started, visit https://tinytapeout.com.

## Set up your Verilog project

1. Add your Verilog files to the `src` folder.
2. Edit the [info.yaml](info.yaml) and update information about your project, paying special attention to the `source_files` and `top_module` properties. If you are upgrading an existing Tiny Tapeout project, check out our [online info.yaml migration tool](https://tinytapeout.github.io/tt-yaml-upgrade-tool/).
3. Edit [docs/info.md](docs/info.md) and add a description of your project.
4. Adapt the testbench to your design. See [test/README.md](test/README.md) for more information.

The GitHub action will automatically build the ASIC files using [OpenLane](https://www.zerotoasiccourse.com/terminology/openlane/).

## Enable GitHub actions to build the results page

- [Enabling GitHub Pages](https://tinytapeout.com/faq/#my-github-action-is-failing-on-the-pages-part)

## Resources

- [FAQ](https://tinytapeout.com/faq/)
- [Digital design lessons](https://tinytapeout.com/digital_design/)
- [Learn how semiconductors work](https://tinytapeout.com/siliwiz/)
- [Join the community](https://tinytapeout.com/discord)
- [Build your design locally](https://www.tinytapeout.com/guides/local-hardening/)

## What next?

- [Submit your design to the next shuttle](https://app.tinytapeout.com/).
- Edit [this README](README.md) and explain your design, how it works, and how to test it.
- Share your project on your social network of choice:
  - LinkedIn [#tinytapeout](https://www.linkedin.com/search/results/content/?keywords=%23tinytapeout) [@TinyTapeout](https://www.linkedin.com/company/100708654/)
  - Mastodon [#tinytapeout](https://chaos.social/tags/tinytapeout) [@matthewvenn](https://chaos.social/@matthewvenn)
  - X (formerly Twitter) [#tinytapeout](https://twitter.com/hashtag/tinytapeout) [@tinytapeout](https://twitter.com/tinytapeout)
