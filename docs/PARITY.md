# Render parity with Firefox

Structural distance between Freedom's and Firefox's render of the same frozen page: 0 is identical, lower
is better (`spec/parity.md` says what it measures and what it does not). Written by `make parity-publish`.

| Version | Pages | Total | Mean | Median | Worst | Pages at 0.50 or less | Reference |
| :-- | --: | --: | --: | --: | --: | --: | :-- |
| 0.0.85 | 90 | 61.47 | 0.68 | 0.34 | 12.42 | 56 | Mozilla Firefox 153.8.0esr |

The corpus grows: compare totals only between versions with the same number of pages.

| Page | Score |
| :-- | --: |
| site-discord | 12.42 |
| site-ipinfo | 3.38 |
| jkanime | 3.31 |
| glued-punct | 2.69 |
| site-react | 2.48 |
| site-github | 2.08 |
| lobsters | 1.80 |
| site-eswikipedia | 1.59 |
| site-andreagrandi | 1.53 |
| grid-areas | 1.34 |
| table-cellpad | 1.32 |
| site-sqlite | 1.31 |
| em-units | 1.30 |
| hackernews | 1.24 |
| inline-flex-buttons | 0.96 |
| site-archwiki | 0.92 |
| site-vue | 0.90 |
| flex-sized-block-item | 0.88 |
| site-gitlab | 0.85 |
| flex-col-maxwidth | 0.77 |
| site-ntp | 0.76 |
| wikipedia | 0.74 |
| float-narrow-parent | 0.73 |
| inline-block-words | 0.71 |
| nested-inline-pills | 0.67 |
| broken-img-card | 0.65 |
| site-mdn | 0.65 |
| huggingface | 0.62 |
| images-data | 0.62 |
| marquee-flex | 0.59 |
| heading-in-link | 0.58 |
| site-bgp | 0.54 |
| site-telegram | 0.54 |
| inline-links | 0.51 |
| site-olduse | 0.49 |
| story-chain | 0.48 |
| table-fit | 0.48 |
| slashdot | 0.46 |
| flex-pct-visual | 0.45 |
| site-arstechnica | 0.43 |
| margin-collapse | 0.41 |
| icon-atom-lead | 0.40 |
| pct-box | 0.38 |
| nav-inline-blocks | 0.35 |
| multicol | 0.34 |
| underline-offset | 0.33 |
| code-lines | 0.32 |
| css-counters | 0.32 |
| inline-block-sized | 0.32 |
| mask-icons | 0.32 |
| jkanime-clamp2 | 0.31 |
| inline-bg-center | 0.30 |
| slashdot-cols | 0.30 |
| ddg-results | 0.25 |
| glow-frame | 0.21 |
| site-osm | 0.21 |
| jkanime-main-col | 0.19 |
| site-animate | 0.19 |
| inline-replaced | 0.18 |
| float-beside | 0.10 |
| jkanime-tile | 0.10 |
| rem-62 | 0.09 |
| scroll-box | 0.09 |
| jkanime-tile2 | 0.08 |
| site-youtube | 0.07 |
| inline-positioned | 0.06 |
| navbox-table | 0.06 |
| flex-column-axes | 0.05 |
| zero-width-min | 0.05 |
| jkanime-clamp | 0.04 |
| jkanime-tile3 | 0.04 |
| float-holds | 0.03 |
| ua-metrics | 0.03 |
| css-table | 0.02 |
| float-pair-bar | 0.02 |
| float-pair-inline-rows | 0.02 |
| nav-flyout | 0.02 |
| site-justpaste | 0.02 |
| stack-behind | 0.02 |
| float-relative-offset | 0.01 |
| grid-calc-aside | 0.01 |
| heading-inherit | 0.01 |
| max-height-flow | 0.01 |
| rail-negative-margin | 0.01 |
| table-in-bordered-section | 0.01 |
| empty-inline-block-atom | 0.00 |
| float-icon-row | 0.00 |
| grid-auto-flow-col | 0.00 |
| pseudo-rule | 0.00 |
| site-oldreddit | 0.00 |
