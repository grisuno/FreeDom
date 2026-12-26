# `tools.changelog`

> Source: [tools/changelog.py:1](../../tools/changelog.py#L1) | language `py` | coverage 20.0% | [API index](../index.md)

Release notes from git: what was committed between each tag and the one before it (make changelog).

Each release also says how many files of source, and how many regenerated artifacts, it touched.
Usage: changelog.py [--last]

## Contents

- **Functions:** [`git`](#git), [`section`](#section), [`version`](#version), [`main`](#main)
- **Constants:** [`GENERATED`](#generated)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_changelog_py__section(["section"])
    n_tools_changelog_py__git(["git"])
    n_tools_changelog_py__main(["main"])
    n_tools_changelog_py__section --> n_tools_changelog_py__git
    n_tools_changelog_py__main --> n_tools_changelog_py__git
    n_tools_changelog_py__main --> n_tools_changelog_py__section
```

## Functions

<a id="git"></a>

### `git`

`function` | [tools/changelog.py:14](../../tools/changelog.py#L14)

```python
def git(*args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `*args` |  |  |  |

*Called by:* [`main`](#main), [`section`](#section)

---

<a id="section"></a>

### `section`

`function` | [tools/changelog.py:18](../../tools/changelog.py#L18)

```python
def section(name, date, old, new)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `date` |  |  |  |
| `old` |  |  |  |
| `new` |  |  |  |

*Calls:* [`git`](#git)

*Called by:* [`main`](#main)

---

<a id="version"></a>

### `version`

`function` | [tools/changelog.py:33](../../tools/changelog.py#L33)

```python
def version(row)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `row` |  |  |  |

---

<a id="main"></a>

### `main`

`function` | [tools/changelog.py:37](../../tools/changelog.py#L37)

```python
def main()
```

*Calls:* [`git`](#git), [`section`](#section)

---

## Constants

<a id="generated"></a>

### `GENERATED`

`constant` | [tools/changelog.py:11](../../tools/changelog.py#L11)

```python
GENERATED
```

---
