# `include/media_probe_audio.h`

> Source: [include/media_probe_audio.h:1](../../include/media_probe_audio.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`mpra_probe`](#mpra_probe)

## Functions

<a id="mpra_probe"></a>

### `mpra_probe`

`function` | [include/media_probe_audio.h:19](../../include/media_probe_audio.h#L19)

```c
int mpra_probe(const uint8_t *d, size_t n, double *seconds);
```

1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller bounds it); 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `seconds` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`mpr_probe`](src.media_probe.c.md#mpr_probe)

---
