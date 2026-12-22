# `fuzz/fuzz_border_collapse.c`

> Source: [fuzz/fuzz_border_collapse.c:1](../../fuzz/fuzz_border_collapse.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_border_collapse.c - any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two halves add up to the border that won (spec/border_collapse.md).

## Contents

- **Macros:** [`NEXT`](#next), [`SIDE`](#side)

## Macros

<a id="next"></a>

### `NEXT`

`macro` | [fuzz/fuzz_border_collapse.c:19](../../fuzz/fuzz_border_collapse.c#L19)

```c
#define NEXT
```

---

<a id="side"></a>

### `SIDE`

`macro` | [fuzz/fuzz_border_collapse.c:20](../../fuzz/fuzz_border_collapse.c#L20)

```c
#define SIDE
```

---
