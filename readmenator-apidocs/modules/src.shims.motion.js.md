# `src/shims/motion.js`

> Source: [src/shims/motion.js:1](../../src/shims/motion.js#L1) | language `js` | coverage 50.0% | [API index](../index.md)

The events of CSS animations and transitions (spec/motion.md 5).

The worker tells what will happen to a node and when; a page that listens hears it from its own timers.

## Contents

- **Functions:** [`nameOf`](#nameof)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_motion_js__nameOf(["nameOf"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_shims_kit_js__later["kit.later"]
    n_src_shims_storage_js__drop["storage.drop"]
    n_src_shims_motion_js__nameOf -.-> n_src_css_expand_fx_c__function
    n_src_shims_motion_js__nameOf -.-> n_src_shims_kit_js__later
    n_src_shims_motion_js__nameOf -.-> n_src_shims_storage_js__drop
```

## Functions

<a id="nameof"></a>

### `nameOf`

`function` | [src/shims/motion.js:12](../../src/shims/motion.js#L12)

```javascript
function nameOf(n, pseudo, what)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `pseudo` |  |  |  |
| `what` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`later`](src.shims.kit.js.md#later), [`drop`](src.shims.storage.js.md#drop)

---
