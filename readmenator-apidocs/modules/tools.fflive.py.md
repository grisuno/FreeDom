# `tools.fflive`

> Source: [tools/fflive.py:1](../../tools/fflive.py#L1) | language `py` | coverage 50.0% | [API index](../index.md)

fflive -- a live page in Firefox at the size of Freedom's window, to compare against it.

JavaScript on, network on, a throwaway profile: what `make gconsole` and a look at a site need.
The console (console.error/warn, uncaught errors, unhandled rejections) is read from the browser's own
log, so nothing is added to the page.

Usage: fflive.py URL [--png out.png] [--eval expr] [--console] [--wait s] [--width N] [--height N]
Exit 0 on success, 1 when Firefox could not load the page.

## Contents

- **Functions:** [`main`](#main)

## Functions

<a id="main"></a>

### `main`

`function` | [tools/fflive.py:23](../../tools/fflive.py#L23)

```python
def main()
```

---
