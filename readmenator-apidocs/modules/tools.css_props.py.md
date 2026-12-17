# `tools.css_props`

> Source: [tools/css_props.py:1](../../tools/css_props.py#L1) | language `py` | coverage 33.3% | [API index](../index.md)

css_props -- the CSSOM property tables of Firefox 153 (spec/js_cssom.md).

A computed CSSStyleDeclaration in Firefox lists 383 longhands in a fixed order and carries one
accessor per spelling on CSSStyleProperties.prototype (camelCase, kebab-case, webkit/Moz aliases:
1152 names). A page can count them, enumerate them and read every value; this tool turns a dump of
Firefox's tables into the C strings the shim installs (src/js_css_props.inc).

Dump (run in Firefox on a page holding <div id=d>x</div>, output one line per row):
  C<TAB>longhand<TAB>computed value on the div              (getComputedStyle order)
  P<TAB>name<TAB>kebab<TAB>canonical<TAB>nlonghands<TAB>value<TAB>longhands,comma,separated
where canonical is the property `style.setProperty(kebab,'inherit')` stores (aliases resolve),
value its computed value on the div and longhands is set only for shorthands.
Usage: css_props.py <firefox-dump.txt> <out.inc>

## Contents

- **Functions:** [`cstr`](#cstr), [`main`](#main)
- **Constants:** [`NAME`](#name), [`VALUE`](#value)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_css_props_py__main(["main"])
    n_tools_css_props_py__cstr(["cstr"])
    n_tools_css_props_py__main --> n_tools_css_props_py__cstr
```

## Functions

<a id="cstr"></a>

### `cstr`

`function` | [tools/css_props.py:25](../../tools/css_props.py#L25)

```python
def cstr(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/css_props.py:29](../../tools/css_props.py#L29)

```python
def main()
```

*Calls:* [`cstr`](#cstr)

---

## Constants

<a id="name"></a>

### `NAME`

`constant` | [tools/css_props.py:21](../../tools/css_props.py#L21)

```python
NAME = re.compile('^-?[A-Za-z][A-Za-z0-9-]*$')
```

---

<a id="value"></a>

### `VALUE`

`constant` | [tools/css_props.py:22](../../tools/css_props.py#L22)

```python
VALUE = re.compile('^[\\x20-\\x7e]*$')
```

---
