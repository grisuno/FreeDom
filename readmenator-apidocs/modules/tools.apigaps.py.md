# `tools.apigaps`

> Source: [tools/apigaps.py:1](../../tools/apigaps.py#L1) | language `py` | coverage 25.0% | [API index](../index.md)

What the page platform of Firefox has and Freedom lacks (`make api-gaps`, spec/js_web.md 12).

Lists every global, prototype member and static of both browsers on the same page, in their real
windows, and prints the difference with the share Freedom covers.

## Contents

- **Functions:** [`firefox`](#firefox), [`freedom`](#freedom), [`main`](#main)
- **Constants:** [`HERE`](#here), [`NAMES`](#names)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_apigaps_py__main(["main"])
    n_tools_apigaps_py__firefox(["firefox"])
    n_tools_apigaps_py__freedom(["freedom"])
    n_tools_apigaps_py__main --> n_tools_apigaps_py__firefox
    n_tools_apigaps_py__main --> n_tools_apigaps_py__freedom
```

## Functions

<a id="firefox"></a>

### `firefox`

`function` | [tools/apigaps.py:20](../../tools/apigaps.py#L20)

```python
def firefox(url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="freedom"></a>

### `freedom`

`function` | [tools/apigaps.py:26](../../tools/apigaps.py#L26)

```python
def freedom(url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/apigaps.py:36](../../tools/apigaps.py#L36)

```python
def main()
```

*Calls:* [`firefox`](#firefox), [`freedom`](#freedom)

---

## Constants

<a id="here"></a>

### `HERE`

`constant` | [tools/apigaps.py:12](../../tools/apigaps.py#L12)

```python
HERE = os.path.dirname(os.path.abspath(__file__))
```

---

<a id="names"></a>

### `NAMES`

`constant` | [tools/apigaps.py:13](../../tools/apigaps.py#L13)

```python
NAMES
```

---
