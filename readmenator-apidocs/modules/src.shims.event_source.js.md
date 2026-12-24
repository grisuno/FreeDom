# `src/shims/event_source.js`

> Source: [src/shims/event_source.js:1](../../src/shims/event_source.js#L1) | language `js` | coverage 25.0% | [API index](../index.md)

Server-sent events (HTML 9.2, spec/js_web.md 10) over the gated fetch: a connection is one request, and a server that ends it is asked again after its retry time.

## Contents

- **Classes:** [`EventSource`](#eventsource)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class EventSource
    EventSource : constructor()
    EventSource : url()
    class EventTarget
    EventTarget <|-- EventSource
```

## Classes

<a id="eventsource"></a>

### `EventSource`

`class` | [src/shims/event_source.js:7](../../src/shims/event_source.js#L7)

```javascript
class EventSource extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#eventsource-constructor) | method |  |
| [`url`](#eventsource-url) | method |  |

<a id="eventsource-constructor"></a>

#### `EventSource.constructor`

`method` | [src/shims/event_source.js:8](../../src/shims/event_source.js#L8)

```javascript
constructor(url, o) { super(); let u; try { u = new g.URL(String(url), g.location.href).href; } catch (e) { throw K.err('SyntaxError', 'An invalid or illegal string was specified'); } const s = { url: u, cred: !!(o && o.withCredentials), state: 0, id: '', retry: 5000 }; V.set(this, s); K.later(() => this.#open()); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |
| `o` |  |  |  |

<a id="eventsource-url"></a>

#### `EventSource.url`

`method` | [src/shims/event_source.js:9](../../src/shims/event_source.js#L9)

```javascript
get url() { return V.get(this).url; } get withCredentials() { return V.get(this).cred; } get readyState() { return V.get(this).state; } close() { V.get(this).state = 2; }
```

**Returns:** `get`

---
