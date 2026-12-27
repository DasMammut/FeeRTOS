# FeeRTOS Kernel Architecture and Technical Reference Manual

[Read the PDF](FeeRTOS-Technical-Reference.pdf) or open the [LaTeX entry point](document.tex). The English A4 manual covers the ATmega4809 kernel, its task and interrupt architecture, synchronization, two allocators, the public API, application integration, and verification.

## Build

Use GNU Make and TeX Live with LuaLaTeX, latexmk and Biber on PATH. The manual uses babel (English), fontspec, Latin Modern Mono, microtype, geometry, titlesec, fancyhdr, caption, needspace, booktabs, tabularx, longtable, siunitx, etoolbox, amsmath, listings, hyperref, cleveref, TikZ and biblatex. Use Biber and biblatex from the same TeX distribution. Builds are local and disable shell escape.

From the repository root:

```sh
make -C docs pdf
```

The build copies `docs/build/document.pdf` to `docs/FeeRTOS-Technical-Reference.pdf`. The `docs/` directory is independently buildable with `make pdf`. Build intermediates are ignored, and `make clean` clears the LaTeX intermediates. If the TeX font cache is read-only, set both `TEXMFCACHE` and `TEXMFVAR` to a writable directory.

## Maintain the manual

Update [metadata](metadata.tex), the revision history in [document.tex](document.tex), and the [source evidence map](data/source-evidence.md) when changing the reviewed baseline. Match API listings and the API index to the public headers. Chapter 14 records the compiler, scope and outcome of the verification probes. The [documentation example](data/examples.c) is separate from the repository's original GPIO program.

The local framework adapts the author's existing [FPGA-RISC manual](https://github.com/DasMammut/FPGA-RISC/tree/d5618327cd5f941ecfc0ef61d3e83e12eaebdbb8/docs), which uses the generic layout, tables, listings and diagram conventions of LaTeX Documentation Kit 0.1.0. The private kit has no general redistribution license. The personal framework here comes from the author's public FPGA-RISC adaptation. The bundled unmodified Liberation Sans faces carry the [SIL Open Font License and copyright notices](framework/fonts/LICENSE.txt). Latin Modern Mono is supplied by TeX Live.
