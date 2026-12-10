# UE0139 Product Reference

The DevLab I2C DRV5055 Hall Effect Sensor Module reference manual is
maintained in [Markdown chapters](chapters/). [book.yml](book.yml) defines the
chapter order and document metadata.

- [Ratings and Specifications](chapters/02-ratings.md)
- [Functional Overview](chapters/03-functional-overview.md)
- [Connectors and Pinouts](chapters/04-connectors-pinouts.md)
- [Board Operation](chapters/05-board-operation.md)
- [Technical References](chapters/08-references.md)

## Local build

Install Pandoc and WeasyPrint, Google Chrome or Chromium. Run from the
repository root:

```sh
./tools/product-reference/build.sh /tmp/ue0139-product-reference
```

The build exports Markdown, HTML, DOCX and PDF. GitHub Actions publishes the
PDF and DOCX with the released board files under `docs/hardware/`.

The source board views, topology and dimensions are in [hardware
resources](../../hardware/resources/). The assets in this directory are sized
for the manual and are derived from the same UE0139 sources. See [the
appendix](chapters/09-appendix.md) for the source schematic revision note.
