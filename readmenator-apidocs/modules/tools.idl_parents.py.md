# `tools.idl_parents`

> Source: [tools/idl_parents.py:1](../../tools/idl_parents.py#L1) | language `py` | coverage 50.0% | [API index](../index.md)

idl_parents -- the interface each Firefox 153 interface inherits from (WebIDL `: Parent`).

`Object.getPrototypeOf(HTMLVideoElement.prototype)` is HTMLMediaElement.prototype in Firefox and
`Object.getPrototypeOf(HTMLDivElement)` is HTMLElement: one-line checks a page can run. This tool
turns a dump of Firefox's chains into the C string the seal applies (src/js_idl_parent.inc,
spec/js_native.md "Herencia de interfaces"); the seal re-links only interfaces both engines have.

Dump (run in Firefox, one line per global constructor):
  Object.getOwnPropertyNames(window).filter(n=>/^[A-Z]/.test(n)&&typeof window[n]==='function'&&window[n].prototype)
    .map(n=>{ var p=Object.getPrototypeOf(window[n].prototype);
      return n+' < '+(p===null?'null':p===Object.prototype?'Object':p.constructor.name)+' / x'; })
Usage: idl_parents.py <firefox-dump.txt> <out.inc>

## Contents

- **Functions:** [`main`](#main)
- **Constants:** [`NAME`](#name), [`ECMASCRIPT`](#ecmascript)

## Functions

<a id="main"></a>

### `main`

`function` | [tools/idl_parents.py:32](../../tools/idl_parents.py#L32)

```python
def main()
```

---

## Constants

<a id="name"></a>

### `NAME`

`constant` | [tools/idl_parents.py:20](../../tools/idl_parents.py#L20)

```python
NAME = re.compile('^[A-Za-z_$][A-Za-z0-9_$]*$')
```

---

<a id="ecmascript"></a>

### `ECMASCRIPT`

`constant` | [tools/idl_parents.py:24](../../tools/idl_parents.py#L24)

```python
ECMASCRIPT
```

---
