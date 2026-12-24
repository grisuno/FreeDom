# Recipe: Reduce File Complexity

Target hotspot: `src/shims/svg_dom.js`
(complexity 0.1, centrality 1.0)

1. Read dependents: `grep -n 'src/shims/svg_dom.js' readmenator-agent/ARCHITECTURE*.md`
2. Extract functions/classes into new files in the same subsystem
3. Update imports
4. Regenerate: `readmenator .`
