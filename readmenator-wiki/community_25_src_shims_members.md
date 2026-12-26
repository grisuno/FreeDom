# src/shims: members

*Community 25 | 2 files | cohesion 1.00*

## Definition

This community groups 2 file(s) rooted at `src/shims` with dominant language js (cohesion 1.00). Central symbols: `External`, `activeViewTransition`, `allowed`, `clonable`, `contentDocument`, `declare`, `dump`, `elementsFromPoint`. Core file: `src/shims/members.js` (18 symbols). Documented purpose: The Fullscreen API's page half (spec/fullscreen.md). The window decides: a request is recorded with an id and.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/shims/fullscreen.js` | js | utility | 10 | yes |
| `src/shims/members.js` | js | utility | 18 | yes |

## Key Symbols

- `allowed` (function, `src/shims/fullscreen.js:10`)
- `fire` (function, `src/shims/fullscreen.js:13`)
- `top` (function, `src/shims/fullscreen.js:14`)
- `refuse` (function, `src/shims/fullscreen.js:17`)
- `laid` (function, `src/shims/fullscreen.js:20`)
- `enter` (function, `src/shims/fullscreen.js:24`)
- `left` (function, `src/shims/fullscreen.js:31`)
- `requestFullscreen` (method, `src/shims/fullscreen.js:45`)
- `fullscreenEnabled` (method, `src/shims/fullscreen.js:53`)
- `exitFullscreen` (method, `src/shims/fullscreen.js:54`)
- `own` (function, `src/shims/members.js:6`)
- `member` (function, `src/shims/members.js:17`)
- `declare` (function, `src/shims/members.js:24`) - Area: 's hreflang;b noHref', DList: 'b compact', Directory: 'b compact', Menu: 'b compact', Legend:
- `word` (function, `src/shims/members.js:29`)
- `willValidate` (method, `src/shims/members.js:38`)
- `validity` (method, `src/shims/members.js:39`)
- `contentDocument` (method, `src/shims/members.js:40`)
- `mozFullScreen` (method, `src/shims/members.js:48`)
- `mozCancelFullScreen` (method, `src/shims/members.js:49`)
- `releaseCapture` (method, `src/shims/members.js:50`)
- `activeViewTransition` (method, `src/shims/members.js:51`)
- `clonable` (method, `src/shims/members.js:55`)
- `pictureInPictureElement` (method, `src/shims/members.js:56`)
- `styleSheets` (method, `src/shims/members.js:57`)
- `elementsFromPoint` (method, `src/shims/members.js:58`)
- `scrollByLines` (method, `src/shims/members.js:97`)
- `dump` (method, `src/shims/members.js:98`)
- `External` (class, `src/shims/members.js:102`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 1
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in src/shims: members changed?
- Should src/shims: members be split, given cohesion 1.00?

## Sources

- `src/shims/fullscreen.js`
- `src/shims/members.js`
