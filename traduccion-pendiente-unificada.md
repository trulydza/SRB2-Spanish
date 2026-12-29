# 📋 Todo lo que Falta por Traducir — Reporte Unificado

Auditoría completa contra el código fuente real de `SRB2/src/` (v2.2.15, actualizado el 28/12/2026).

> [!NOTE]
> **Correcciones respecto a la versión anterior de este documento:**
> - **Falsos `[x]` corregidos en `m_menu.c`:** Pausa de Record Attack, submenús de equipos, descripciones de modos de juego, estilos de juego y prompts de rebind/gamepad figuraban como traducidos, pero siguen en inglés en el código.
> - **Strings fantasma/obsoletos eliminados:** Los 11 strings listados antes en `hu_stuff.c` y las ~18 cadenas del `mserv.c` antiguo (pre-HTTP) no existen en 2.2.15. `"Unlocked:"` (`f_finale.c:1594`) está en `#if 0` y `"Game saved.\n"` (`g_game.c:4889`) es solo debug (`cv_debug`).
> - **Rutas corregidas a 2.2.15:** Los mensajes reales de join/leave/kick/ban están en `netcode/d_clisrv.c`, el renombrado en `netcode/d_netcmd.c`, el progreso de conexión en `netcode/client_connection.c` y los rechazos del servidor en `netcode/server_connection.c`.
> - **Nuevos pendientes detectados:** Chat/HUD de demos en `hu_stuff.c`, menús de addons/video/borrado/multijugador en `m_menu.c`, HUD de espectador/reaparecer en `st_stuff.c`, intermisión en `y_inter.c`, emblemas en `m_cond.c`, errores de demos en `g_demo.c`, pausa/tutorial en `d_main.c`, mensajes de carrera/CTF/Super en `p_user.c`, `p_spec.c`, `p_mobj.c`, `p_setup.c`, y subtítulos cerrados (`sounds.c`).

---

## 1. `hu_stuff.c` — Chat, Demos y Rankings ✅ *(Lote 21)*

- [x] `">ERROR: The chat is muted. You can't say anything."` → `">ERROR: El chat est\xE1 silenciado. No puedes decir nada."` *(L435, L950)*
- [x] `">ERROR: You have been muted. You can't say anything."` → `">ERROR: Has sido silenciado. No puedes decir nada."` *(L437, L952)*
- [x] `"\x82NOTICE: \x80Invalid command format. Correct format is '/pm<playernum> '."` → `"\x82""AVISO: \x80""Formato inv\xE1lido. Usa '/pm<numjugador> '."` *(L479, L486; variante `'/pm<player num> '` en L982, L989)*
- [x] `"\x82NOTICE: \x80Player %d does not exist."` → `"\x82""AVISO: \x80""El jugador %d no existe."` *(L498, L1000)*
- [x] `"Cannot send sayto in Say-Team."` → `"No puedes enviar mensajes privados en el chat de equipo."` *(L968)*
- [x] `"SERVER"` → `"SERVIDOR"` *(L715, `Got_Saycmd`)*
- [x] `"\x82[PM]"` / `"\x82[TO]"` / `"\x85[TEAM]"` / `"\x84[TEAM]"` → `"\x82[MP]"` / `"\x82[PARA]"` / `"\x85[EQUIPO]"` / `"\x84[EQUIPO]"` *(L800, L808, L817, L819)*
- [x] `"Say: "` / `"Team: "` / `"Say-Team: "` → `"Decir: "` / `"Equipo: "` *(L1457 `HU_DrawChat`, L1602 `HU_DrawChat_Old`)*
- [x] `"Chat has been muted."` / `"You have been muted."` → `"El chat ha sido silenciado."` / `"Has sido silenciado."` *(L1478, L1480)*
- [x] `"NO RESULT."` → `"SIN RESULT."` *(L1588, autocompletado `/pm`)*
- [x] `"%s's replay"` → `"Repetici\xF3n de %s"` *(L1724, `HU_DrawDemoInfo`)*
- [x] `"SCORE:"` / `"TIME:"` / `"RINGS:"` → `"PUNTOS:"` / `"TIEMPO:"` / `"ANILLOS:"` *(L1727, L1730, L1741, `HU_DrawDemoInfo`)*
- [x] `"Resynching"` → `"Resincronizando"` *(L1822, L1825, `HU_Drawer` — `resynch_text[20]`)*
- [x] `"HOLD TO RETRY..."` → `"MANT\xC9N PARA REINTENTAR..."` *(L1849, `HU_Drawer`, Record Attack)*
- [x] `"TIME"` / `"POINT LIMIT"` / `"NUMBER OF LAPS"` → `"TIEMPO"` / `"L\xCDMIT. PUNTOS"` / `"VUELTAS"` *(L2546, L2552, L2560, `HU_DrawRankings`)*

---

## 2. `netcode/` — Join / Leave / Kick / Conexión ✅ *(Lote 21, salvo `Maximum players reached`)*

### `netcode/d_clisrv.c` *(chat de partida vía `HU_AddChatText`)*
- [x] `"\x82*%s has rejoined the game (player %d)"` → `"\x82*%s se reuni\xF3 a la partida (jugador %d)"` *(L295)*
- [x] `"\x82*%s has joined the game (player %d)"` → `"\x82*%s se uni\xF3 a la partida (jugador %d)"` *(L297)*
- [x] `"\x82*%s has been kicked (No reason given)"` → `"\x82*%s fue expulsado (sin motivo)"` *(L430)*
- [x] `"\x82*%s left the game (Broke ping limit)"` → `"\x82*%s sali\xF3 de la partida (l\xEDmite de ping superado)"` *(L434)*
- [x] `"\x82*%s left the game (Synch failure)"` → `"\x82*%s sali\xF3 de la partida (fallo de sincronizaci\xF3n)"` *(L438)*
- [x] `"\x82*%s left the game (Connection timeout)"` → `"\x82*%s sali\xF3 de la partida (tiempo de espera agotado)"` *(L473)*
- [x] `"\x82*%s left the game"` → `"\x82*%s sali\xF3 de la partida"` *(L478)*
- [x] `"\x82*%s has been banned (No reason given)"` → `"\x82*%s fue baneado (sin motivo)"` *(L482)*
- [x] `"\x82*%s has been kicked (%s)"` → `"\x82*%s fue expulsado (%s)"` *(L487)*
- [x] `"\x82*%s has been banned (%s)"` → `"\x82*%s fue baneado (%s)"` *(L492)*
- [x] `"\x82*%s has left the game (Inactive for too long)"` → `"\x82*%s sali\xF3 de la partida (inactivo demasiado tiempo)"` *(L496)*

### `netcode/client_connection.c` *(pantalla de conexión; rechazos cliente ya traducidos en Lote 20)*
- [x] `"Downloading game state..."` → `"Descargando estado del juego..."` *(L126, `CL_DrawConnectionStatus`)*
- [x] `"Waiting to download game state..."` → `"Esperando para descargar estado del juego..."` *(L131, `CL_DrawConnectionStatus`)*
- [x] `"Checking server addon list..."` → `"Comprobando complementos del servidor..."` *(L135, `CL_DrawConnectionStatus`)*

### `netcode/d_netcmd.c` *(mensajes visibles en chat / HUD)*
- [x] `"\x82*%s renamed to %s"` → `"\x82*%s cambi\xF3 su nombre a %s"` *(L1174, `SetPlayerName`)*
- [x] `"\x85*You must wait to change your name again"` → `"\x85*Debes esperar para cambiar tu nombre de nuevo"` *(L1324, `SendNameAndColor`)*
- [x] Eventos de equipos/Tag/espectador (`Got_Teamchange`, L2902–2930): autobalance, cambio de equipo rojo/azul, `"\xA1%s ahora la trae!\n"`, `"%s ya no la trae.\n"`, `"%s entr\xF3 en la partida.\n"`, `"%s ahora es espectador.\n"` *(9 cadenas)*
- [x] Pausa/silencio/admin: `"Partida pausada/reanudada por %s\n"` *(L2179, L2181)*, `"El servidor ha reiniciado las puntuaciones.\n"` *(L2304)*, silenciar jugador *(L2571–2580)*, silenciar chat *(L5065–5067)*, admin otorgado/retirado *(L3144, L3197)*

### `netcode/server_connection.c` *(enviados al cliente cuando hospedas un servidor)*
- [x] `"Incompatible."` → `"Incompatible."` *(L375, idéntico en español)*
- [x] `"You have been banned\nfrom the server."` → `"Has sido baneado\ndel servidor."` *(L380–381)*
- [x] `"Wrong player count."` → `"N\xFAmero de jugadores incorrecto."` *(L386)*
- [x] `"The server is not accepting\njoins for the moment."` → `"El servidor no est\xE1 aceptando\nnuevas conexiones por ahora."` *(L394–395)*
- [ ] `"Maximum players reached: %d"` — **⚠️ NO traducir sin actualizar `client_connection.c:1318`** (`strstr(reason, "Maximum players reached")` activa la espera de hueco libre) *(L400)*
- [x] `"The serveris broadcasting a file\nrequested by a Lua script.\nPlease wait a bit and then\ntry rejoining."` → `"El servidor est\xE1 enviando un archivo\nsolicitado por un script Lua.\nEspera un momento y vuelve\na intentarlo."` *(L408–411)*
- [x] `"Too many people are connecting.\nPlease wait %d seconds and then\ntry rejoining."` → `"Demasiada gente conect\xE1ndose.\nEspera %d segundos y vuelve\na intentarlo."` *(L421–423)*
- [x] `"Bad player name"` → `"Nombre de jugador inv\xE1lido"` *(L460)*
- [x] `"Server couldn't send info, please try again"` → `"El servidor no pudo enviar la info,\nint\xE9ntalo de nuevo"` *(L471)*

---

## 3. `m_menu.c` — Menús y UI ✅ *(Lote 22, salvo aviso legal opcional)*

### Pausa en Record Attack / Contrarreloj (`MAPauseMenu`, L530–534)
- [x] `"Emblem Hints..."` → `"Pistas de emblemas..."` *(L530)*
- [x] `"Continue"` → `"Continuar"` *(L532)*
- [x] `"Retry"` → `"Reintentar"` *(L533)*
- [x] `"Abort"` → `"Abandonar"` *(L534)*

### Submenús de Equipos (L629–636)
- [x] `"Scramble Method"` → `"M\xE9todo de mezcla"` *(L629)*
- [x] `"Select Team"` → `"Elegir equipo"` *(L635)*
- [x] `"Confirm"` → `"Confirmar"` *(L630, L636)*

### Descripciones de modos de juego (`gametypedesc`, L641–648)
- [x] Co-op, Competition, Race, Match, Team Match, Tag, Hide & Seek, CTF *(8 textos completos en español)*

### Estilos de juego y descripciones (`PlaystyleNames` / `PlaystyleDesc`, L4465–4514)
- [x] `"\x86Strafe\x80"` / `"Manual"` / `"Autom\xE1tico"` / `"Anal\xF3gico antiguo??"` y sus 4 descripciones completas

### Buscador de servidores y salas online (L11116–11650)
- [x] `"Searching for servers..."` → `"Buscando servidores..."` *(L11116, L11270)*
- [x] `"Please wait."` → `"Por favor espera."` *(L11117, L11194, L11271, L11480)*
- [x] `"Select a room"` → `"Selecciona una sala"` *(L11170)*
- [x] `"Don't connect to the Master Server."` → `"No conectar al servidor maestro."` *(L11177)*
- [x] `"Checking for updates..."` → `"Buscando actualizaciones..."` *(L11190)*
- [x] `"Fetching room info..."` → `"Obteniendo info de sala..."` *(L11192, L11479)*
- [x] `"<Select to change>"` / `"<Unlisted Mode>"` / `"<Offline Mode>"` → `"<Elegir para cambiar>"` / `"<Modo oculto>"` / `"<Modo sin conexi\xF3n>"` *(L11213, L11609, L11421)*
- [x] `"%u of %d"` → `"%u de %d"` *(L11220)*
- [x] `"No servers found"` → `"No se encontraron servidores"` *(L11226)*
- [x] `"\x83" "Cheats"` → `"\x83" "Trucos"` *(L11240)*
- [x] `"Ping: %u"` / `"Jug.: %02d/%02d"` / `"Modo: %.11s..."` / `"Modo: %s"` *(L11245–11255)*
- [x] `"Server settings"` → `"Ajustes del servidor"` *(L11606)*
- [x] `"No selectable levels found.\n"` → `"No hay niveles seleccionables.\n"` *(L11650)*

### Configuración de jugador multijugador (`M_DrawSetupMultiPlayerMenu`, L12232–12510)
- [x] `"Name"` → `"Nombre"` *(L12232)*
- [x] `"Character"` → `"Personaje"` *(L12246)*
- [x] `"Save as default"` → `"Guardar por defecto"` *(L12510)*

### Requisitos de Extras / Desbloqueables (`M_DrawChecklist`, L7186–7304)
- [x] `"Juega durante %d hora%s %d minuto%s"` (+ variantes horas/minutos/segundos) *(L7186–7197)*
- [x] `"Visit %s"` → `"Visita %s"` *(L7217)*
- [x] `"Beat %s with all emeralds"` / `"Beat %s in Ultimate mode"` / `"Get all rings in %s"` / `"Beat %s"` *(L7220–7230)*
- [x] `"Get %d points in %s"` / `"Beat %s in %d:%02d.%02d"` / `"Get %d rings in %s"` *(L7250–7259)*
- [x] `"Get %d points over all maps"` / `"Get a total time of less than %d:%02d.%02d"` / `"Get %d rings over all maps"` *(L7275–7284)*
- [x] `" with all emeralds"` / `"Beat the game %d times%s"` / `"Beat the game%s"` *(L7294–7299)*
- [x] `"Collect %s%d emblems"` (`"todos los "`) *(L7304)*
*(Nota: los requisitos de NiGHTS en L7320–7345 ya estaban traducidos.)*

### Pistas de emblemas, Sound Test, Guardado y Estadísticas
- [x] `"%d of %d"` → `"%d de %d"` *(L7448)*
- [x] `"No hint available for this emblem."` → `"No hay pista disponible para este emblema."` *(L7482)*
- [x] `"None - "` → `"Ninguna - "` *(L7741, Sound Test)*
- [x] `"NO FILE"` / `"FILE %d"` → `"SIN DATOS"` / `"RANURA %d"` *(L8326, L8396)*
- [x] `"\x85WARNING:\x80 Cheats have been activated."` / `"Progress will not be saved."` → `"\x85""AVISO:\x80 Se han activado trucos."` / `"El progreso no se guardar\xE1."` *(L8631–8632)*
- [x] `"%i horas, %i minutos, %i segundos"` / `"(%d sin terminar)"` / `"(completo)"` *(L9690, L9731, L9733)*

### Selector de niveles y Complementos (Addons)
- [x] `"Gametype"` → `"Modo de juego"` *(L5308)*
- [x] `"Visit \x83SRB2.ORG/ADDONS\x80 to get & make addons!"` → `"\xA1Visita \x83SRB2.ORG/ADDONS\x80 para conseguir y crear complementos!"` *(L6233)*
- [x] Mensajes de carpeta inexistente / vacía / demasiado profunda / máximo de addons / archivo no cargado / cargado con errores o advertencias / confirmar script de consola *(L6376, L6404–6411, L6706, L6725, L6739)*

### Controles, Gamepad, Video, Borrado y Misceláneos
- [x] `"Show \"FOCUS LOST\""` → `"Mostrar \"FOCO PERDIDO\""` *(L1346, `OP_VideoOptionsMenu`)*
- [x] `"Are you sure you want to erase\n%s?\n\n(Press 'Y' to confirm)\n"` + `"datos de Contrarreloj"` / `"datos de Extras"` / `"TODOS los datos del juego"` *(L13085–13094)*
- [x] `"Unavailable"` / `"None"` → `"No disponible"` / `"Ninguno"` *(L13180, L13184, `M_SetupJoystickMenu`)*
- [x] Aviso de gamepad ocupado por otro jugador *(L13263–13266, L13293–13296)*
- [x] `" or "` → `" o "` *(L13474, `M_DrawControl`)*
- [x] Aviso de tecla de pausa en Record Attack *(L13571–13578 — `static char tmp[220]`)*
- [x] `"Hit the new key for\n%s\nESC for Cancel"` → `"Pulsa la nueva tecla para\n%s\nESC para Cancelar"` *(L13597–13603 — `static char tmp[96]`)*
- [x] Selector de resolución (`M_DrawVideoMode`, L13796–13855) *(~12 cadenas)*
- [x] `"Yes"` → `"S\xED"` *(L14100)*, `"None"` → `"Ninguno"` *(L14137)*, `"* MODIFICADO, TRUCOS ACTIVOS *"` *(L14143)*
- [ ] `QuitScreenMessages[3]` *(L14169–14193, aviso legal/copyright — opcional)*

---

## 4. `st_stuff.c` e `y_inter.c` — HUD especial e intermisión ✅ *(Lote 23)*

### `st_stuff.c`
- [x] `"BAD DEMO!!"` → `"\xA1""DEMO INV\xC1LIDA!"` *(L1256)*
- [x] `"Respawn in %d..."` → `"Reapareces en %d..."` *(L2329)*
- [x] `"\x82""JUMP:""\x80 Respawn"` → `"\x82""SALTO:""\x80 Reaparecer"` *(L2331)*
- [x] `"\x82""JUMP:""\x80 Rise"` / `"\x82""SPIN:""\x80 Lower"` → `"\x82""SALTO:""\x80 Subir"` / `"\x82""GIRO:""\x80 Bajar"` *(L2341–2342)*
- [x] `"\x82""Wait for the stage to end..."` → `"\x82""Espera a que termine la fase..."` *(L2345)*
- [x] `"You'll steal a life on respawn..."` → `"Robar\xE1s una vida al reaparecer..."` *(L2368)*
- [x] `"Wait to respawn..."` → `"Espera para reaparecer..."` *(L2370, L2373)*
- [x] `"\x82""FIRE:""\x80 Enter game"` → `"\x82""FUEGO:""\x80 Entrar"` *(L2377)*
- [x] `"%d player%s remaining"` → `"%d jugador%s restante%s"` *(L2415)*
- [x] `"\x82""You are blindfolded!"` → `"\x82""\xA1Tienes los ojos vendados!"` *(L2426)*
- [x] `"Waiting for players to hide..."` → `"Esperando a que se escondan..."` *(L2427)*
- [x] `"Hide before time runs out!"` → `"\xA1""Esc\xF3ndete antes de que acabe el tiempo!"` *(L2430)*
- [x] `"Flee before you are hunted!"` → `"\xA1Huye antes de que te atrapen!"` *(L2432)*
- [x] `"You cannot move while hiding."` → `"No puedes moverte mientras te escondes."` *(L2441)*
- [x] `"Viewpoint:"` → `"Vista:"` *(L2815)*

### `y_inter.c`
- [x] `"\x82" "50 rings, no shield"` → `"\x82" "50 anillos, sin escudo"` *(L584)*
- [x] `"\x82" "press " "\x80" "spin"` / `"\x82" "mid-" "\x80" "jump"` → `"\x82" "pulsa " "\x80" "giro"` / `"\x82" "en el " "\x80" "aire"` *(L585–586)*
- [x] `"Time Over"` → `"Sin tiempo"` *(L947, `sstrtime[12]`)*; `"Game Over"` se mantiene en inglés según `GUIA.md`

---

## 5. `d_main.c`, `g_game.c`, `m_cond.c`, `g_demo.c` — Pausa, Emblemas, Guardado y Demos ✅ *(Lote 23)*

- [x] `d_main.c:596` — `"Game Paused"` → `"Juego Pausado"`
- [x] `d_main.c:1027` — Aviso al salir del tutorial para guardar controles recomendados *(tecla física sigue siendo `Y`/`Enter`)*
- [x] `m_cond.c:280` — `"Got \"%s\" emblem!\\"` → `"\xA1Obtuviste el emblema \"%s\"!\\"` *(CEcho en pantalla)*
- [x] `g_game.c:2304` — `"\x82*Bot %s has been removed"` → `"\x82*El bot %s ha sido eliminado"`
- [x] `g_game.c:4785` — Variante `#ifdef SAVEGAME_OTHERVERSIONS` de guardado de otra versión
- [x] `g_game.c:4790` — `"Save game from different version\n\nPress ESC\n"` → `"Partida guardada de otra versi\xF3n\n\nPulsa ESC\n"`
- [x] `g_game.c:4811` — `"Savegame file corrupted\n\nPress ESC\n"` → `"Archivo de guardado da\xF1""ado\n\nPulsa ESC\n"`
- [ ] `g_game.c:5192` — `"Zone"` *(se mantiene según `M_LevelTr()`)*
- [x] `g_game.c:3403` — `"The round has ended.\n"` → `"La ronda ha terminado.\n"`
- [x] `g_demo.c:1714, 1726` — 2 avisos de addons de demo faltantes/con error (`M_StartMessage`)
- [x] `g_demo.c:2029–2262` — 11 mensajes de error al reproducir una demo (`G_DoPlayDemo` → `M_StartMessage`)

---

## 6. Gameplay Multijugador (`p_inter.c`, `p_user.c`, `p_spec.c`, `p_mobj.c`, `p_setup.c`) ✅ *(Lote 23)*

### `p_inter.c` — Combate PvP, Peligros, Tag y CTF
- [x] **NiGHTS CEcho:** `"\\\\\\\\\\\\\\\\Super Paraloop"` → `"\\\\\\\\\\\\\\\\S\xFAper Paraloop"` *(L1309; los otros 4 powerups de NiGHTS ya están traducidos)*
- [x] **CTF / banderas:** `"bandera roja"` / `"bandera azul"` *(L896, L901, L4529, L4534)*, `"%s devolvi\xF3 la %c%s%c a la base.\n"` *(L921)*, `"\xA1%s tom\xF3 la %c%s%c!\n"` *(L938)*, `"%s lanz\xF3/solt\xF3 la %c%s%c.\n"` *(L4539, L4541)*
- [x] **Combate PvP / Ringslinger (`P_HitDeathMessages`, L2106–2158):** 16 mensajes de armas/auras + `"(difunto) "` + `"mat\xF3"`/`"golpe\xF3"`
- [x] **Muerte ambiental (`P_HitDeathMessages`, L2165–2236):** 11 mensajes (pinchos, lava, agua peligrosa, electricidad, ahogamiento, aplastamiento, abismo, espacio, magia de Eggman) + `"eliminado"`/`"golpeado"`
- [x] **Tag / Hide & Seek (`P_CheckTimeLimit` / `P_CheckSurvivors`, L2279–3279):** doble puntaje por sobrevivir, jugador IT salió, `"\xA1%s ahora la trae!\n"`, todos atrapados, sin jugadores para IT, `"\xA1%s fue encontrado!\n"`
- [x] **Super CEcho:** `"%s\\ya no es s\xFAper.\\\\\\\\"` *(L2683, L3436)*

### `p_user.c`, `p_spec.c`, `p_mobj.c`, `p_setup.c`
- [x] `p_user.c:1387, 1428, 4428` — `"%s\\ahora es s\xFAper.\\\\\\\\"` / `"%s\\ya no es s\xFAper.\\\\\\\\"` *(CEcho)*
- [x] `p_user.c:2276` — `"%s ha completado el nivel.\n"`
- [x] `p_user.c:9134` — `"%s caus\xF3 un mundo de dolor.\n"`
- [x] `p_user.c:10633–10741` — Cambio de equipo no permitido, cambio a equipo rojo/azul, `"\xA1%s ahora la trae!\n"`, `"%s entr\xF3 en la partida.\n"`, esperar a la próxima ronda *(6 cadenas)*
- [x] `p_user.c:11818` — `"%s se qued\xF3 sin tiempo.\n"`
- [x] `p_spec.c:4601` — `"%s%s\200\\CAPTUR\xD3 LA BANDERA %s%s\200.\\\\\\\\"` + `"AZUL"`/`"ROJA"` *(CEcho CTF)*
- [x] `p_spec.c:4701–4705` — Carrera terminada, vuelta final, vuelta `%u` *(3 cadenas)*
- [x] `p_mobj.c:9999, 10012` — `"La \205bandera roja/azul\200 volvi\xF3 a la base.\n"`
- [x] `p_setup.c:7972` — `"Speeding off to..."` → `"Yendo hacia..."` *(pantalla de carga)*
- [x] `p_setup.c:7573` — `"No hay jugadores disponibles para traerla. Esperando jugadores.\n"`

---

## 7. Opcionales / Baja Prioridad ⚪

- [ ] **Subtítulos cerrados (Closed Captions):** `sounds.c` tiene **289 captions únicos (482 entradas)** (ej. `"Dying"`, `"Ring loss"`, `"Bubble gasp"`), más 5 dinámicos en `p_enemy.c:4229,4264`, `p_inter.c:310,333` y `p_user.c:1585,1722,1731`. Solo visibles si se activa la opción de accesibilidad.
- [ ] **Nombres de teclas (`g_input.c:241–557`):** **⚠️ No traducir `keynames[]` directamente** porque rompe la lectura de `config.cfg` y `setcontrol`; requeriría una tabla separada solo para mostrar en el menú.
- [ ] **Objectplace (`m_cheat.c:1483–1487`):** 5 líneas CEcho de ayuda en modo desarrollador.
- [ ] **Fallback de skins (`r_skins.c:210,212,889`):** `"Someone"` / `"Super "`.
- [ ] **Easter egg final (`f_finale.c:2179,2181`):** `"[S] %s: Engage."` / `"[S] Eggman: Abscond."` (`cv_soundtest == 413`).
- [ ] **Solo consola (`CONS_Printf` / `CONS_Alert`):**
  - `netcode/mserv.c` y `http-mserv.c` (~9 mensajes reales de registro/listado del master server en 2.2.15).
  - `netcode/d_netfil.c` y `d_net.c` (descargas de addons, `ping`).
  - `netcode/d_netcmd.c` (~80+ respuestas de comandos de consola/admin).
  - `m_misc.c`, `g_demo.c`, `console.c`, `m_cheat.c`, `s_sound.c`, `sdl/i_video.c` (comandos y alertas técnicas).

---

## 📊 Resumen Total (Visibles al jugador)

| # | Bloque / Archivos | Estado | Prioridad |
|---|-------------------|--------|-----------|
| 1 | `hu_stuff.c` (chat, demos, rankings) | ✅ Lote 21 | 🔴 Alta |
| 2 | `netcode/` (`d_clisrv`, `client_connection`, `d_netcmd`, `server_connection`) | ✅ Lote 21 *(salvo `Maximum players reached`)* | 🔴 Alta |
| 3 | `m_menu.c` (menús, modos, servidores, addons, video, rebind) | ✅ Lote 22 *(salvo aviso legal opcional)* | 🔴🟠 Alta/Media |
| 4 | `st_stuff.c` e `y_inter.c` (HUD especial e intermisión) | ✅ Lote 23 | 🟠 Media |
| 5 | `d_main.c`, `g_game.c`, `m_cond.c`, `g_demo.c` | ✅ Lote 23 | 🟠🟡 Media/Baja |
| 6 | Gameplay MP (`p_inter`, `p_user`, `p_spec`, `p_mobj`, `p_setup`) | ✅ Lote 23 | 🟡 Media/Opcional |
| 7 | Opcionales (`sounds.c` captions, `g_input.c`, consola) | ⚪ Pendientes (opcionales) | ⚪ Opcional |
| | **Total visibles (bloques 1–6)** | **✅ 100% completados (Lotes 21–23)** | |

---

## 🛠️ Flujo de Trabajo para Traducir, Compilar y Probar

### 1. Localizar y comprobar el string en el código C
Verifica que no sea una palabra clave de consola (cvar) o un comando de red estricto (`command.c` y tablas `CV_PossibleValue_t` **nunca** se traducen). Revisa si las cadenas vecinas calculan ancho con `V_StringWidth` o usan buffers fijos (`char tmp[...]`).

### 2. Modificar con seguridad
Usa un script Python con `assert data.count(b'...') == 1` o edita preservando terminadores nulos y especificadores de formato (`%s`, `%d`).
Sustituciones de glifos en hex para tildes/eñes:
- `\xE1` = á, `\xE9` = é, `\xED` = í, `\xF3` = ó, `\xFA` = ú
- `\xC1` = Á, `\xC9` = É, `\xCD` = Í, `\xD3` = Ó, `\xDA` = Ú
- `\xF1` = ñ, `\xD1` = Ñ, `\xBF` = ¿, `\xA1` = ¡
- *(Si la siguiente letra es un carácter hexadecimal válido `0-9 a-f A-F`, separa el literal: `"\xE9""ditos"`).*

### 3. Compilar
- **Windows (MSYS2 MinGW64):** ver sección *Compilación en Windows* en `GUIA.md`.
- **Linux (CachyOS / Arch / Ubuntu):**
  ```bash
  make -C SRB2/src LINUX64=1 NOUPX=1 -j$(nproc)
  ```

### 4. Probar cambios en el juego
- **Nivel directo (ej. Greenflower 1):** `-file addons/srb2_spanish_gfx.pk3 -warp 1`
- **Mensajes de red y multijugador:** levantar un servidor local (`-dedicated -warp 1`) y conectar en otra ventana (`-connect 127.0.0.1`).
- **Comandos útiles en consola (`~`):** `exitlevel`, `devmode 1`, `god`.
