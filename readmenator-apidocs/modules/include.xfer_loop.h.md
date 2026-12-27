# `include/xfer_loop.h`

> Source: [include/xfer_loop.h:1](../../include/xfer_loop.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`xl_forget`](#xl_forget)

## Functions

<a id="xl_forget"></a>

### `xl_forget`

`function` | [include/xfer_loop.h:22](../../include/xfer_loop.h#L22)

```c
void xl_forget(void);
```

Closes, soon, every connection no request is using: what they carried last stays in their buffers until then.

---
