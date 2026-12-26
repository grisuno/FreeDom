# `tools.parity_report`

> Source: [tools/parity_report.py:1](../../tools/parity_report.py#L1) | language `py` | coverage 33.3% | [API index](../index.md)

The parity score as a release publishes it and as CI holds it (spec/parity.md, "Published score").

parity_report.py gate    BASE.tsv NOW.tsv         exit 1 when a page, or the whole, got worse
parity_report.py publish NOW.tsv OUT.md VERSION   the table a release carries

## Contents

- **Functions:** [`load`](#load), [`accepted`](#accepted), [`gate`](#gate), [`publish`](#publish), [`main`](#main)
- **Constants:** [`PAGE_SLACK`](#page_slack), [`ACCEPTED`](#accepted), [`TOTAL_SLACK`](#total_slack)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_parity_report_py__gate(["gate"])
    n_tools_parity_report_py__accepted(["accepted"])
    n_tools_parity_report_py__load(["load"])
    n_tools_parity_report_py__publish(["publish"])
    n_tools_parity_report_py__main(["main"])
    n_tools_parity_report_py__gate --> n_tools_parity_report_py__accepted
    n_tools_parity_report_py__gate --> n_tools_parity_report_py__load
    n_tools_parity_report_py__publish --> n_tools_parity_report_py__load
    n_tools_parity_report_py__main --> n_tools_parity_report_py__gate
    n_tools_parity_report_py__main --> n_tools_parity_report_py__publish
```

## Functions

<a id="load"></a>

### `load`

`function` | [tools/parity_report.py:16](../../tools/parity_report.py#L16)

```python
def load(path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |

*Called by:* [`gate`](#gate), [`publish`](#publish)

---

<a id="accepted"></a>

### `accepted`

`function` | [tools/parity_report.py:24](../../tools/parity_report.py#L24)

```python
def accepted()
```

Pages whose distance grew because they became more correct: name, the score accepted, why.

*Called by:* [`gate`](#gate)

---

<a id="gate"></a>

### `gate`

`function` | [tools/parity_report.py:37](../../tools/parity_report.py#L37)

```python
def gate(base_path, now_path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base_path` |  |  |  |
| `now_path` |  |  |  |

*Calls:* [`accepted`](#accepted), [`load`](#load)

*Called by:* [`main`](#main)

---

<a id="publish"></a>

### `publish`

`function` | [tools/parity_report.py:51](../../tools/parity_report.py#L51)

```python
def publish(now_path, out_path, version)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now_path` |  |  |  |
| `out_path` |  |  |  |
| `version` |  |  |  |

*Calls:* [`load`](#load)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/parity_report.py:74](../../tools/parity_report.py#L74)

```python
def main()
```

*Calls:* [`gate`](#gate), [`publish`](#publish)

---

## Constants

<a id="page_slack"></a>

### `PAGE_SLACK`

`constant` | [tools/parity_report.py:11](../../tools/parity_report.py#L11)

```python
PAGE_SLACK = 0.5
```

---

<a id="accepted"></a>

### `ACCEPTED`

`constant` | [tools/parity_report.py:12](../../tools/parity_report.py#L12)

```python
ACCEPTED = 'tests/parity/accepted.tsv'
```

---

<a id="total_slack"></a>

### `TOTAL_SLACK`

`constant` | [tools/parity_report.py:13](../../tools/parity_report.py#L13)

```python
TOTAL_SLACK = 0.02
```

---
