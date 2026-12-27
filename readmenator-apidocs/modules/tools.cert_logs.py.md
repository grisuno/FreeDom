# `tools.cert_logs`

> Source: [tools/cert_logs.py:1](../../tools/cert_logs.py#L1) | language `py` | coverage 20.0% | [API index](../index.md)

Generate src/cert_log_known.c: cert_logs.py CTKnownLogs.h ROOTS_DIR > out (spec/cert_log.md).

## Contents

- **Functions:** [`c_bytes`](#c_bytes), [`logs`](#logs), [`roots`](#roots), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_cert_logs_py__main(["main"])
    n_tools_cert_logs_py__c_bytes(["c_bytes"])
    n_tools_cert_logs_py__logs(["logs"])
    n_tools_cert_logs_py__roots(["roots"])
    n_tools_cert_logs_py__main --> n_tools_cert_logs_py__c_bytes
    n_tools_cert_logs_py__main --> n_tools_cert_logs_py__logs
    n_tools_cert_logs_py__main --> n_tools_cert_logs_py__roots
```

## Functions

<a id="c_bytes"></a>

### `c_bytes`

`function` | [tools/cert_logs.py:6](../../tools/cert_logs.py#L6)

```python
def c_bytes(raw, pad)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `raw` |  |  |  |
| `pad` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="logs"></a>

### `logs`

`function` | [tools/cert_logs.py:11](../../tools/cert_logs.py#L11)

```python
def logs(text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="roots"></a>

### `roots`

`function` | [tools/cert_logs.py:30](../../tools/cert_logs.py#L30)

```python
def roots(folder)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `folder` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/cert_logs.py:42](../../tools/cert_logs.py#L42)

```python
def main()
```

*Calls:* [`c_bytes`](#c_bytes), [`logs`](#logs), [`roots`](#roots)

---
