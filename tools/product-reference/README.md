# DevLab I2C DRV5055 Hall Effect Sensor Product Reference Source

MPN **UE0139** · Product Reference

[book.yml](book.yml) defines the order of the [Markdown chapters](chapters/). The [hardware guide](../../hardware/README.md) links the schematic and [board views](../../hardware/resources/). The manual uses figures derived from the UE0139 board files. See the [appendix](chapters/09-appendix.md) for the schematic revision note.

- [Ratings](chapters/02-ratings.md)
- [Functional Overview](chapters/03-functional-overview.md)
- [Connectors and Pinouts](chapters/04-connectors-pinouts.md)
- [Board Operation](chapters/05-board-operation.md)
- [Reference Documentation](chapters/08-references.md)

## Build

Run from the repository root with Pandoc and WeasyPrint or a supported Chrome/Chromium installation.

```bash
bash tools/product-reference/build.sh
```

The builder writes Markdown, DOCX, HTML and PDF to `build/product-reference/` by default. Pass an output directory as the first argument to change the location. GitHub Actions publishes the PDF and DOCX alongside the hardware downloads.

## Figure Sizes

Use chapter image widths of up to 4.25 in for board views, 6.2 in for technical
drawings, 5.4 in for pinouts, 6 in for diagrams, 5.8 in for connection guides
and 2.6 in for software screenshots. Preserve the original aspect ratio.

## Chapter Pagination

Let subsections flow across pages. Reserve explicit breaks for chapters and
figures that require a full page.
