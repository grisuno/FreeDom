# url_clean — una dirección no lleva el identificador del clic

Módulo puro `url_clean` (`ucl_`). Las redes de anuncios y de correo cosen un identificador **por persona** a los
enlaces (`fbclid`, `gclid`, `mc_eid`…): une la visita al sitio nuevo con la cuenta del anterior aunque las cookies de
terceros estén bloqueadas. Firefox (protección estricta) y Brave los quitan; Freedom lo hace siempre.

## Contrato

- `ucl_strip(url, out, cap)`: 1 = `out` es la dirección sin ellos; 0 = no había nada que quitar (o `cap` no basta, o
  `NULL`) y `out` no se toca.
- **Dado** un parámetro de la consulta cuyo nombre exacto (con mayúsculas) está en la lista, con o sin `=`,
  **entonces** desaparece; el orden y los bytes de los demás no cambian. Si no queda ninguno, desaparece también el `?`.
- El fragmento y la ruta no se tocan.
- La lista solo tiene identificadores de un clic o de una persona. Las etiquetas de campaña (`utm_*`) describen el
  enlace, no a quien lo pulsa: se quedan.

## Quién lo usa

`secure_fetch` (`get_follow`), solo cuando el destino es un **documento** (`cfg.dest == RQM_DOCUMENT`) y `GET`: en la
dirección pedida, y en cada salto que cruza a **otro sitio**. Un salto dentro del mismo sitio se respeta: uno que
vuelve a poner el parámetro haría un bucle. `final_url` sale limpia, y con ella la barra, el historial y `location`.

## Fuera de alcance

Subrecursos y `POST`; parámetros dentro del fragmento; nombres codificados con `%`.
