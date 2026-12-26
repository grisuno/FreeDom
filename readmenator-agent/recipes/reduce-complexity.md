# Recipe: Reduce File Complexity

Target hotspot: `src/shims/web_audio.js`
(complexity 0.2, centrality 1.0)

1. Read dependents: `grep -n 'src/shims/web_audio.js' readmenator-agent/ARCHITECTURE*.md`
2. Extract functions/classes into new files in the same subsystem
3. Update imports
4. Regenerate: `readmenator .`
