# flat_tree (`ft_`) — árbol compuesto con shadow roots

DOM §4.2.2.3. El motor guarda juntos, bajo el host, sus hijos light y los nodos de su shadow root.

- Durante UNA derivación de la vista los hijos light se mueven al `<slot>` que les toca; la maquetación y
  la herencia leen el árbol plano, y al acabar cada nodo vuelve a su sitio exacto.
- Los selectores leen el árbol del autor (`ft_logical_parent`): un nodo proyectado sigue siendo hijo de su host.
- `lxb_dom_node_t.user`: bit 0 = hijo directo del shadow root; bit 1 = hoja apagada por script
  (`disabled`, CSSOM §6.2); el resto = host de un `<slot>` con nodos proyectados.
- Cota: `FT_MAX_MOVES` proyecciones por derivación; las que sobran se quedan donde estaban.

`::slotted()` se resuelve en el lado JS (`spec/js_dom.md` §7k.1), no aquí.
