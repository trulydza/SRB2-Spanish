// SONIC ROBO BLAST 2
//-----------------------------------------------------------------------------
// Copyright (C) 1993-1996 by id Software, Inc.
// Copyright (C) 1998-2000 by DooM Legacy Team.
// Copyright (C) 1999-2023 by Sonic Team Junior.
//
// This program is free software distributed under the
// terms of the GNU General Public License, version 2.
// See the 'LICENSE' file for more details.
//-----------------------------------------------------------------------------
/// \file  sounds.c
/// \brief music/sound tables, and related sound routines

#include "doomtype.h"
#include "i_sound.h"
#include "sounds.h"
#include "s_sound.h"
#include "r_defs.h"
#include "r_skins.h"
#include "z_zone.h"
#include "w_wad.h"
#include "lua_script.h"

//
// Information about all the sfx
//

sfxinfo_t S_sfx[NUMSFX] =
{

/*****
	Legacy doesn't use the PITCH variable, so now it is used for
	various flags. See soundflags_t.
*****/
  // S_sfx[0] needs to be a dummy for odd reasons. (don't modify this comment)
//  name, singularity, priority, pitch, volume, data, length, skinsound, usefulness, lumpnum, caption
  {"none" ,  false,   0,  0, -1, NULL, 0,        -1,  -1, LUMPERROR, "///////////////////////////////"}, // maximum length

  // A HUMBLE REQUEST FROM YOUR FRIENDLY NEIGHBORHOOD toaster!
  //
  // If you see a caption that's just "" (shows the lumpname in-game),
  // and you intend to use the sound associated with it in a mod,
  // PLEASE give it a caption through SOC or Lua.
  //
  // If the first character of the caption is '/', no caption will be
  // produced; only do  this for "unimportant" sounds that aren't used
  // to indicate gameplay.
  //
  // (to whomstever updates the sounds list wiki page for 2.2, please
  // either copy this comment across, or make sure its desire is
  // codified in the initial paragraph of the page.)
  //
  // Closed Captioning may be a niche feature, but it's an important one.
  // Thank you! ^u^

  // Skin Sounds
  {"altdi1", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLDET1, -1, LUMPERROR, "Muriendo"},
  {"altdi2", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLDET2, -1, LUMPERROR, "Muriendo"},
  {"altdi3", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLDET3, -1, LUMPERROR, "Muriendo"},
  {"altdi4", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLDET4, -1, LUMPERROR, "Muriendo"},
  {"altow1", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLPAN1, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"altow2", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLPAN2, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"altow3", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLPAN3, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"altow4", false, 192, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLPAN4, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"victr1", false,  64, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLVCT1, -1, LUMPERROR, "/"},
  {"victr2", false,  64, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLVCT2, -1, LUMPERROR, "/"},
  {"victr3", false,  64, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLVCT3, -1, LUMPERROR, "/"},
  {"victr4", false,  64, SF_X8AWAYSOUND,     -1, NULL, 0, SKSPLVCT4, -1, LUMPERROR, "/"},
  {"gasp" ,  false,  64, 0,                  -1, NULL, 0,   SKSGASP, -1, LUMPERROR, "Tomando aire"},
  {"jump" ,  false, 140, 0,                  -1, NULL, 0,   SKSJUMP, -1, LUMPERROR, "Salto"},
  {"pudpud", false,  64, 0,                  -1, NULL, 0, SKSPUDPUD, -1, LUMPERROR, "Vuelo cansado"},
  {"putput", false,  64, 0,                  -1, NULL, 0, SKSPUTPUT, -1, LUMPERROR, "Vuelo"}, // not as high a priority
  {"spin" ,  false, 100, 0,                  -1, NULL, 0,   SKSSPIN, -1, LUMPERROR, "Giro"},
  {"spndsh", false,  64, SF_TOTALLYSINGLE,   -1, NULL, 0, SKSSPNDSH, -1, LUMPERROR, "Spindash"},
  {"thok" ,  false,  96, 0,                  -1, NULL, 0,   SKSTHOK, -1, LUMPERROR, "Thok"},
  {"zoom" ,  false, 120, SF_TOTALLYSINGLE,   -1, NULL, 0,   SKSZOOM, -1, LUMPERROR, "Lanzamiento giro"},
  {"skid",   false,  64, SF_NOINTERRUPT,     -1, NULL, 0,   SKSSKID, -1, LUMPERROR, "Derrape"},

  // Ambience/background objects/etc
  {"ambint",  true,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "M\xFAsica disco molesta"},

  {"alarm",  false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Alarma"},
  {"buzz1",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descarga el\xE9""ctrica"},
  {"buzz2",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descarga el\xE9""ctrica"},
  {"buzz3",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Superficie loca"},
  {"buzz4",   true,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Zumbido"},
  {"crumbl",  true, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Desmoron\xE1ndose"}, // Platform Crumble Tails 03-16-2001
  {"fire",   false,   8, SF_NOINTERRUPT,     -1, NULL, 0, -1, -1, LUMPERROR, "Lanzallamas"},
  {"grind",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Roce met\xE1lico"},
  {"laser",   true,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Zumbido l\xE1ser"},
  {"mswing", false,  16, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Maza balance\xE1ndose"},
  {"pstart", false, 100, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "/"},
  {"pstop",  false, 100, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe triturador"},
  {"steam1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chorro de vapor"}, // Tails 06-19-2001
  {"steam2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chorro de vapor"}, // Tails 06-19-2001
  {"wbreak",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Madera rompi\xE9ndose"},
  {"ambmac", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Maquinaria"},
  {"spsmsh",  true,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impacto fuerte"},

  {"rainin",  true,  24, SF_OUTSIDESOUND,    -1, NULL, 0, -1, -1, LUMPERROR, "Lluvia"},
  {"litng1", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Rayo"},
  {"litng2", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Rayo"},
  {"litng3", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Rayo"},
  {"litng4", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Rayo"},
  {"athun1", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Trueno"},
  {"athun2", false,  16, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Trueno"},

  {"amwtr1", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr2", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr3", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr4", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr5", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr6", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr7", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"amwtr8", false,  12, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriente"},
  {"bubbl1", false,  11, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"bubbl2", false,  11, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"bubbl3", false,  11, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"bubbl4", false,  11, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"bubbl5", false,  11, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"floush", false,  16, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"},
  {"splash", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Glub"}, // labeling sfx_splash as "glub" and sfx_splish as "splash" seems wrong but isn't
  {"splish", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chapoteo"}, // Splish Tails 12-08-2000
  {"wdrip1", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip2", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip3", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip4", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip5", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip6", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip7", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wdrip8", false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Goteo"},
  {"wslap",  false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chapoteo"}, // Water Slap Tails 12-13-2000

  {"doora1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Abri\xE9ndose"},
  {"doorb1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Abri\xE9ndose"},
  {"doorc1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Puerta abri\xE9ndose"},
  {"doorc2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cerrando de golpe"},
  {"doord1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Abri\xE9ndose chirriando"},
  {"doord2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cerrando de golpe"},
  {"eleva1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Iniciando ascensor"},
  {"eleva2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ascensor en marcha"},
  {"eleva3", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Frenando ascensor"},
  {"elevb1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Iniciando ascensor"},
  {"elevb2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ascensor en marcha"},
  {"elevb3", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Frenando ascensor"},

  {"ambin2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Vibraciones"},
  {"lavbub", false,  64, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Lava burbujeante"},
  {"rocks1", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Rocas cayendo"},
  {"rocks2", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Rocas cayendo"},
  {"rocks3", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Rocas cayendo"},
  {"rocks4", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Rocas cayendo"},
  {"rumbam", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"},
  {"rumble", false,  64, SF_X4AWAYSOUND|SF_X8AWAYSOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"},

  // Game objects, etc
  {"appear", false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Plataforma aparece"},
  {"bkpoof", false,  70, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n Armaged\xF3n"},
  {"bnce1",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote"}, // Boing!
  {"bnce2",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Dispersi\xF3n"}, // Boing!
  {"cannon", false,  64, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Disparo potente"},
  {"cgot" ,   true, 120, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Esmeralda obtenida"}, // Got Emerald! Tails 09-02-2001
  {"cybdth", false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n"},
  {"deton",   true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido amenazante"},
  {"ding",    true, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Ding"},
  {"dmpain", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o a m\xE1quina"},
  {"drown",  false, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ahog\xE1ndose"},
  {"fizzle", false, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Chispa el\xE9""ctrica"},
  {"gbeep",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido amenazante"}, // Grenade beep
  {"wepfir", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando arma"}, // defaults to thok
  {"ghit" ,  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salpicadura de baba"},
  {"gloop",  false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chapoteo"},
  {"gspray", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzando baba"},
  {"gravch", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Reciclador"},
  {"itemup",  true, 255, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Brillo"},
  {"jet",    false,   8, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Motor a reacci\xF3n"},
  {"jshard",  true, 167, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Transferencia vida"}, // placeholder repurpose; original string was "Got Shard"
  {"lose" ,  false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fallo"},
  {"lvpass", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cartel girando"},
  {"mindig", false,   8, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Excavando t\xFAnel"},
  {"mixup",   true, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Teletransporte"},
  {"monton", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Monitor Dorado activo"},
  {"pogo" ,  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote mec\xE1nico"},
  {"pop"  ,  false,  78, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pop"},
  {"rail1",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando riel"},
  {"rail2",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Riel estrell\xE1ndose"},
  {"rlaunc", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando"},
  {"shield", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Compasi\xF3n"}, // generic GET!
  {"wirlsg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Torbellino"}, // Whirlwind GET!
  {"forcsg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo de Fuerza"}, // Force GET!
  {"frcssg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo d\xE9""bil"}, // Force GET...? (consider making a custom shield with this instead of a single-hit force shield!)
  {"elemsg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Elemental"}, // Elemental GET!
  {"armasg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Armaged\xF3n"}, // Armaggeddon GET!
  {"attrsg", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Atracci\xF3n"}, // Attract GET!
  {"shldls", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o"}, // You LOSE!
  {"spdpad", false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acelerador"},
  {"spkdth", false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pinchado"},
  {"spring", false, 112, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Resorte"},
  {"statu1",  true,  64, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Empujando estatua"},
  {"statu2",  true,  64, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Empujando estatua"},
  {"strpst",  true, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Checkpoint"},
  {"supert",  true, 127, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Transformaci\xF3n"},
  {"telept", false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impulso"},
  {"tink" ,  false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tink"},
  {"token" ,  true, 224, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ficha obtenida"},
  {"trfire",  true,  60, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "L\xE1ser disparado"},
  {"trpowr",  true, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Cargando energ\xED""a"},
  {"turhit", false,  40, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Impacto l\xE1ser"},
  {"wdjump", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salto torbellino"},
  {"shrpsp",  true,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Coj\xEDn giratorio"},
  {"shrpgo", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzamiento"},
  {"mswarp", false,  60, SF_X8AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Perdiendo control"},
  {"mspogo",  true,  60, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Atravesando"},
  {"boingf", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebotando"},
  {"corkp",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corcho disparado"},
  {"corkh",  false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impacto de corcho"},
  {"alart",  false, 200, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1""Atrapado!"},
  {"vwre",   false, 200, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1""Clon enemigo!"},
  {"bowl",   false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Bolos"},
  {"chuchu", false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Bocina de tren"},
  {"bsnipe", false, 200, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1""Batazo!"},
  {"sprong", false, 112, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Resorte potente"},
  {"lvfal1",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo"},
  {"pscree", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1""CHILLIDO!"},
  {"iceb",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Hielo crujiendo"},
  {"shattr",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Haci\xE9ndose a\xF1icos"},
  {"antiri",  true, 255, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Agotamiento"},

  // Menu, interface
  {"chchng", false, 120, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Puntaje"},
  {"dwnind", false, 212, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Buscando aire"},
  {"emfind", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido de radar"},
  {"flgcap", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Bandera capturada"},
  {"menu1",   true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido de men\xFA"},
  {"oneup",   true, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Vida extra"},
  {"ptally",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Conteo"}, // Point tally is identical to menu for now
  {"radio",  false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aviso"},
  {"wepchg",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cambio de arma"}, // Weapon switch is identical to menu for now
  {"wtrdng",  true, 212, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acuafobia"}, // make sure you can hear the DING DING! Tails 03-08-2000
  {"zelda",  false, 120, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descubrimiento"},
  {"adderr",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Error"},
  {"notadd",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rechazar"},
  {"addfil",  true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aceptar"},

  // NiGHTS
  {"ideya",  false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xC9xito"},
  {"xideya", false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xC9xito"}, // Xmas
  {"nbmper", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Parachoques"},
  {"nxbump", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Parachoques"}, // Xmas
  {"ncchip", false, 204, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chip obtenido"},
  {"ncitem", false, 204, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Especial obtenido"},
  {"nxitem", false, 204, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Especial obtenido"}, // Xmas
  {"ngdone",  true, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Inicio tiempo extra"},
  {"nxdone",  true, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Inicio tiempo extra"}, // Xmas
  {"drill1", false,  48, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Taladro"},
  {"drill2", false,  48, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Taladro"},
  {"ncspec", false, 204, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mejora"}, // Tails 12-15-2003
  {"nghurt", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o"},
  {"ngskid", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Freno brusco"},
  {"hoop1",  false, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aro"},
  {"hoop2",  false, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aro+"},
  {"hoop3",  false, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aro++"},
  {"hidden", false, 204, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descubrimiento"},
  {"prloop", false, 104, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "R\xE1""faga de viento"},
  {"timeup",  true, 256, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cuenta atr\xE1s siniestra"},
  {"ngjump", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salto"},
  {"peww",   false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Piu"},

  // Halloween
  {"lntsit", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cacolinterna despierta"},
  {"lntdie", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cacolinterna vencida"},
  {"pumpkn", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Calabaza aplastada"}, // idspispopd
  {"ghosty", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Risas"},

  // Mario
  {"koopfr" , true, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Fuego"},
  {"mario1", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe"},
  {"mario2", false, 127, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe seco"},
  {"mario3", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mejora"},
  {"mario4",  true,  78, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Moneda obtenida"},
  {"mario5", false,  78, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pisot\xF3n"},
  {"mario6", false,  60, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salto"},
  {"mario7", false,  32, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fuego"},
  {"mario8", false,  48, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o"},
  {"mario9",  true, 120, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mejora apareciendo"},
  {"marioa",  true, 192, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Vida extra"},
  {"thwomp",  true, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Golpazo"},

  // Black Eggman
  {"bebomb", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Gran explosi\xF3n"},
  {"bechrg", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Cargando energ\xED""a"},
  {"becrsh", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Choque"},
  {"bedeen", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Choque met\xE1lico"},
  {"bedie1", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman llorando"},
  {"bedie2", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman llorando"},
  {"beeyow", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Maquinaria fallando"},
  {"befall", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Golpe met\xE1lico"},
  {"befire", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Disparando baba"},
  {"beflap", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Salto mec\xE1nico"},
  {"begoop", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Disparo potente"},
  {"begrnd", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Roce met\xE1lico"},
  {"behurt", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman asombrado"},
  {"bejet1", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Carga de propulsor"},
  {"belnch", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Salto mec\xE1nico"},
  {"beoutb", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Disparo fallido"},
  {"beragh", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman gritando"},
  {"beshot", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Lanzando misil"},
  {"bestep", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Pisot\xF3n mec\xE1nico"},
  {"bestp2", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Pisot\xF3n mec\xE1nico"},
  {"bewar1", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman riendo"},
  {"bewar2", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman riendo"},
  {"bewar3", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman riendo"},
  {"bewar4", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Eggman riendo"},
  {"bexpld", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n"},
  {"bgxpld", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n"},

  // Cybrakdemon
  {"beelec", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Electricidad"},
  {"brakrl", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Despegue cohete"},
  {"brakrx", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n cohete"},

  // Sonic 1 sounds
  {"s1a0",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a1",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a2",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a3",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a4",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a5",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a6",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a7",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a8",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1a9",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1aa",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ab",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mordisco"},
  {"s1ac",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ad",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ae",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1af",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b0",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b1",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b2",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b3",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b4",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b5",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b6",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b7",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b8",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1b9",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ba",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1bb",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1bc",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1bd",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1be",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1bf",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c0",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c1",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c2",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c3",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c4",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c5",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c6",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c7",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c8",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1c9",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ca",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1cb",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1cc",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1cd",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1ce",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s1cf",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},

  // Sonic 2 sounds
  {"s220",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s221",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s222",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s223",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s224",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s225",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s226",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s227",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s228",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s229",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s22f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s230",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s231",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s232",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s233",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s234",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s235",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s236",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s237",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s238",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s239",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s23f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s240",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s241",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s242",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s243",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s244",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s245",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s246",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s247",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s248",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s249",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s24f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s250",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s251",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s252",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s253",   false, 255, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s254",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s255",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s256",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s257",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s258",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s259",   false,  96, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s25f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s260",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},

  // S3&K sounds
  {"s3k2b",   true, 120, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Esmeralda obtenida"}, // Got Emerald!
  {"s3k33",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Brillo"}, // stereo in original game, identical to latter
  {"s3k34",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Brillo"}, // mono in original game, identical to previous
  {"s3k35",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o"},
  {"s3k36",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Derrape"},
  {"s3k37",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pinchado"},
  {"s3k38",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tomando aire"},
  {"s3k39",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chapoteo"},
  {"s3k3a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo"},
  {"s3k3b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ahog\xE1ndose"},
  {"s3k3c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Giro"},
  {"s3k3d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pop"},
  {"s3k3e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo de Fuego"},
  {"s3k3f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Burbuja"},
  {"s3k40",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Onda magn\xE9tica"},
  {"s3k41",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo Trueno"},
  {"s3k42",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Doble giro"},
  {"s3k43",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n de fuego"},
  {"s3k44",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote burbuja"},
  {"s3k45",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descarga de rayo"},
  {"s3k46",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Transformaci\xF3n"},
  {"s3k47",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Polvo elev\xE1ndose"},
  {"s3k48",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pulso"},
  {"s3k49",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impacto"},
  {"s3k4a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Agarre"},
  {"s3k4b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chapoteo"},
  {"s3k4c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe fuerte"},
  {"s3k4d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando bala"},
  {"s3k4e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Gran explosi\xF3n"},
  {"s3k4f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzallamas"},
  {"s3k50",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Sirena"},
  {"s3k51",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cayendo"},
  {"s3k52",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pincho"},
  {"s3k53",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cargando energ\xED""a"},
  {"s3k54",  false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Disparando"}, // MetalSonic shot fire
  {"s3k55",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mov. mec\xE1nico"},
  {"s3k56",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aterrizaje pesado"},
  {"s3k57",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallido"},
  {"s3k58",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Mov. mec\xE1nico"},
  {"s3k59",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Desmoron\xE1ndose"},
  {"s3k5a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Apuntando"},
  {"s3k5b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido de men\xFA"},
  {"s3k5c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chispa el\xE9""ctrica"},
  {"s3k5d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe fuerte"},
  {"s3k5e",  false, 127, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Soltando carga"},
  {"s3k5f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe triturador"},
  {"s3k60",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acelerando"},
  {"s3k61",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Taladrando"},
  {"s3k62",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salto"},
  {"s3k63",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Checkpoint"},
  {"s3k64",  false,  64, SF_NOMULTIPLESOUND, -1, NULL, 0, -1, -1, LUMPERROR, "Traqueteo"},
  {"s3k65",  false, 255, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Esfera obtenida"}, // Blue Spheres
  {"s3k66",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fin etapa especial"},
  {"s3k67",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzando misil"},
  {"s3k68",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Descubrimiento"},
  {"s3k69",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Interruptor"},
  {"s3k6a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Especial superada"},
  {"s3k6b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pu\xF1""etazo"},
  {"s3k6c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallido"},
  {"s3k6d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3k6e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Da\xF1o mec\xE1nico"},
  {"s3k6f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"},
  {"s3k70",   true,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallido"},
  {"s3k71",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo b\xE1sico"},
  {"s3k72",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Movimiento"},
  {"s3k73",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Teletransporte"},
  {"s3k74",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Gong"},
  {"s3k75",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Subiendo"},
  {"s3k76",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Clic"},
  {"s3k77",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Globo explotado"},
  {"s3k78",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Im\xE1n"},
  {"s3k79",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Carga el\xE9""ctrica"},
  {"s3k7a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Saliendo de lava"},
  {"s3k7b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote suave"},
  {"s3k7c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Im\xE1n"},
  {"s3k7d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3k7e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Polvo"},
  {"s3k7f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Congelado"},
  {"s3k80",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pinchos de hielo"},
  {"s3k81",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallido"},
  {"s3k82",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallido"},
  {"s3k83",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Derrumb\xE1ndose"},
  {"s3k84",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cargando energ\xED""a"},
  {"s3k85",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Apag\xE1ndose"},
  {"s3k86",  false, 128, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Alarma"},
  {"s3k87",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote"},
  {"s3k88",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Chirrido met\xE1lico"},
  {"s3k89",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tecnolog\xED""a avanzada"},
  {"s3k8a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Boing"},
  {"s3k8b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe potente"},
  {"s3k8c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Zumbido de energ\xED""a"},
  {"s3k8d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "/"},
  {"s3k8e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acelerando"},
  {"s3k8f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Abriendo"},
  {"s3k90",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impacto"},
  {"s3k91",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cerrado"},
  {"s3k92",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fantasma"},
  {"s3k93",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escape de gas"},
  {"s3k94",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pincho"},
  {"s3k95",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Erupci\xF3n de lava"},
  {"s3k96",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aterrizaje"},
  {"s3k97",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Viento"},
  {"s3k98",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pincho cayendo"},
  {"s3k99",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Rebote"},
  {"s3k9a",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Clic"},
  {"s3k9b",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Golpe triturador"},
  {"s3k9c",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "S\xFAper Esmeralda"},
  {"s3k9d",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fijando blanco"},
  {"s3k9e",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1Pum!"},
  {"s3k9f",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Transformaci\xF3n"},
  {"s3ka0",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzamiento"},
  {"s3ka1",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3ka2",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzamiento"},
  {"s3ka3",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Carga creciente"},
  {"s3ka4",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cargando energ\xED""a"},
  {"s3ka5",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3ka6",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fallo magn\xE9tico"},
  {"s3ka7",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido cuenta atr\xE1s"},
  {"s3ka8",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Energ\xED""a"},
  {"s3ka9",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acuafobia"},
  {"s3kaa",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Parachoques"},
  {"s3kab",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab3", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab4", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab5", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab6", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab7", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab8", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kab9", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kaba", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kabb", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kabc", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kabd", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kabe", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kabf", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Spindash"},
  {"s3kac",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Continuaci\xF3n obtenida"},
  {"s3kad",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1YA!"},
  {"s3kae",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Paleta de pinball"},
  {"s3kaf",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "A Etapa Especial"},
  {"s3kb0",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Puntaje"},
  {"s3kb1",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Resorte"},
  {"s3kb2",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fallo"},
  {"s3kb3",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Teletransporte"},
  {"s3kb4",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Explosi\xF3n"},
  {"s3kb5",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tintineo"},
  {"s3kb6",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzamiento giro"},
  {"s3kb7",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tambor"},
  {"s3kb8",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cartel girando"},
  {"s3kb9",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"s3kba",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Vuelo"},
  {"s3kbb",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Vuelo cansado"},
  {"s3kbcs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3kbcl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""}, // long version of previous
  {"s3kbds", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fortaleza a\xE9rea"},
  {"s3kbdl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Fortaleza a\xE9rea"}, // ditto
  {"s3kbes", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Volando"},
  {"s3kbel", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Volando"}, // ditto
  {"s3kbfs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Turbina"},
  {"s3kbfl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Turbina"}, // ditto
  {"s3kc0s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Turbina"},
  {"s3kc0l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Turbina"}, // ditto
  {"s3kc1s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ventilador"},
  {"s3kc1l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ventilador"}, // ditto
  {"s3kc2s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzallamas"},
  {"s3kc2l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lanzallamas"}, // ditto
  {"s3kc3s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Levitaci\xF3n"},
  {"s3kc3l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Levitaci\xF3n"}, // ditto
  {"s3kc4s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando l\xE1ser"},
  {"s3kc4l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparando l\xE1ser"}, // ditto
  {"s3kc5s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acelerando motor"},
  {"s3kc5l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acelerando motor"}, // ditto
  {"s3kc6s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Orbitando"},
  {"s3kc6l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Orbitando"}, // ditto
  {"s3kc7s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Apuntando"},
  {"s3kc7l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Apuntando"}, // ditto
  {"s3kc8s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Desliz\xE1ndose"},
  {"s3kc8l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Desliz\xE1ndose"}, // ditto
  {"s3kc9s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Balance\xE1ndose"},
  {"s3kc9l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Balance\xE1ndose"}, // ditto
  {"s3kcas", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Energ\xED""a"},
  {"s3kcal", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Energ\xED""a"}, // ditto
  {"s3kcbs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"},
  {"s3kcbl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"}, // ditto
  {"s3kccs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallando"},
  {"s3kccl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Estallando"}, // ditto
  {"s3kcds", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"},
  {"s3kcdl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo siniestro"}, // ditto
  {"s3kces", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "T\xFAnel de viento"},
  {"s3kcel", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Remolino de polvo"}, // ditto
  {"s3kcfs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3kcfl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""}, // ditto
  {"s3kd0s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Subiendo"},
  {"s3kd0l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Subiendo"}, // ditto
  {"s3kd1s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3kd1l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""}, // ditto
  {"s3kd2s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Girando"},
  {"s3kd2l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Cadena movi\xE9ndose"}, // ditto
  {"s3kd3s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Excavando"},
  {"s3kd3l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Excavando"}, // ditto
  {"s3kd4s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Motor"},
  {"s3kd4l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Motor"}, // ditto
  {"s3kd5s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lava cayendo"},
  {"s3kd5l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Lava cayendo"}, // ditto
  {"s3kd6s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"s3kd6l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""}, // ditto
  {"s3kd7s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Movimiento"},
  {"s3kd7l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Movimiento"}, // ditto
  {"s3kd8s", false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Aceleraci\xF3n"}, // Sharp Spin (maybe use the long/L version?)
  {"s3kd8l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Aceleraci\xF3n"}, // ditto
  {"s3kd9s", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Magnetismo"},
  {"s3kd9l", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Magnetismo"}, // ditto
  {"s3kdas", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Clic"},
  {"s3kdal", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Clic"}, // ditto
  {"s3kdbs", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriendo en agua"},
  {"s3kdbl", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Corriendo en agua"}, // ditto

  // 3D Blast sounds (the "missing" ones are direct copies of S3K's, no minor differences what-so-ever)
  {"3db06",  false,  96, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Recolecci\xF3n"},
  {"3db09",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "P\xEDo"},
  {"3db14",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pitido"},
  {"3db16",  false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},

  // Sonic CD sounds
  {"cdfm00", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Derrape"},
  {"cdfm01", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm02", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Salto"},
  {"cdfm03", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Muriendo"},
  {"cdfm04", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "P\xE9rdida de anillos"},
  {"cdfm05", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Brillo"},
  {"cdfm06", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pop"},
  {"cdfm07", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Escudo"},
  {"cdfm08", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Resorte"},
  {"cdfm09", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm10", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm11", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm12", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm13", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm14", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm15", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm16", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm17", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm18", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm19", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm20", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm21", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm22", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm23", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm24", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm25", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm26", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm27", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm28", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm29", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tomando aire"},
  {"cdfm30", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Checkpoint"},
  {"cdfm31", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Teletransporte"},
  {"cdfm32", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm33", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm34", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm35", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm36", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm37", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm38", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ahog\xE1ndose"},
  {"cdfm39", false, 128, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm40", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Energ\xED""a arriba"},
  {"cdfm41", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm42", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm43", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm44", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Tiempo extra"},
  {"cdfm45", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm46", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm47", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm48", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm49", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Acuafobia"},
  {"cdfm50", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm51", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm52", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm53", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm54", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm55", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm56", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Teletransporte"},
  {"cdfm57", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm58", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm59", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm60", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm61", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm62", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Impulso veloz"},
  {"cdfm63", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm64", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm65", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm66", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm67", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm68", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm69", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm70", false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm71", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm72", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm73", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm74", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm75", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm76", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm77", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm78", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdfm79", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdpcm0", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Futuro."},
  {"cdpcm1", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Pasado."},
  {"cdpcm2", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1Muy bien!"},
  {"cdpcm3", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Me largo de aqu\xED..."},
  {"cdpcm4", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1S\xED!"},
  {"cdpcm5", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1Genial!"},
  {"cdpcm6", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Risitas"},
  {"cdpcm7", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "\xA1""Ay!"},
  {"cdpcm8", false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"cdpcm9", false,  96, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Parachoques"},

  // Knuckles Chaotix sounds
  {"kc2a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc2b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc2c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc2d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc2e",   false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc2f",   false,  96, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc30",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc31",   false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc32",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc33",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc34",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc35",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc36",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc37",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc38",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc39",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc3f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc40",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc41",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc42",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Confirmar"},
  {"kc43",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc44",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc45",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc46",   false,  96, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc47",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc48",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Elegir"},
  {"kc49",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc4a",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc4b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc4c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Disparo pop"},
  {"kc4d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Energ\xED""a arriba"},
  {"kc4e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc4f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc50",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc51",   false,  64, SF_X2AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc52",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc53",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc54",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc55",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc56",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc57",   false, 128, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Puro terror"},
  {"kc58",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc59",   false, 128, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Encoger"},
  {"kc5a",   false, 128, SF_X4AWAYSOUND,     -1, NULL, 0, -1, -1, LUMPERROR, "Crecer"},
  {"kc5b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc5c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc5d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc5e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc5f",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc60",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc61",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc62",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc63",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc64",   false,  96, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Retumbo aterrador"},
  {"kc65",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Sin energ\xED""a"},
  {"kc66",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc67",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc68",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc69",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc6b",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, "Ascendiendo"},
  {"kc6c",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc6d",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},
  {"kc6e",   false,  64, 0,                  -1, NULL, 0, -1, -1, LUMPERROR, ""},

  // skin sounds free slots to add sounds at run time (Boris HACK!!!)
  // initialized to NULL
};

char freeslotnames[sfx_freeslot0 + NUMSFXFREESLOTS + NUMSKINSFXSLOTS][7];

// Prepare free sfx slots to add sfx at run time
void S_InitRuntimeSounds (void)
{
	sfxenum_t i;
	INT32 value;
	char soundname[10];

	for (i = sfx_freeslot0; i <= sfx_lastskinsoundslot; i++)
	{
		value = (i+1) - sfx_freeslot0;

		if (value < 10)
			sprintf(soundname, "fre00%d", value);
		else if (value < 100)
			sprintf(soundname, "fre0%d", value);
		else if (value < 1000)
			sprintf(soundname, "fre%d", value);
		else
			sprintf(soundname, "fr%d", value);

		strcpy(freeslotnames[value-1], soundname);

		S_sfx[i].name = freeslotnames[value-1];
		S_sfx[i].singularity = false;
		S_sfx[i].priority = 0;
		S_sfx[i].pitch = 0;
		S_sfx[i].volume = -1;
		S_sfx[i].data = NULL;
		S_sfx[i].length = 0;
		S_sfx[i].skinsound = -1;
		S_sfx[i].usefulness = -1;
		S_sfx[i].lumpnum = LUMPERROR;
		//strlcpy(S_sfx[i].caption, "", 1);
		S_sfx[i].caption[0] = '\0';
	}
}

sfxenum_t sfxfree = sfx_freeslot0;

// Add a new sound fx into a free sfx slot.
//
sfxenum_t S_AddSoundFx(const char *name, boolean singular, INT32 flags, boolean skinsound)
{
	sfxenum_t i;

	if (skinsound)
	{
		for (i = sfx_skinsoundslot0; i < NUMSFX; i++)
		{
			if (S_sfx[i].priority)
				continue;
			break;
		}
	}
	else
		i = sfxfree;

	if (i < NUMSFX)
	{
		strncpy(freeslotnames[i-sfx_freeslot0], name, 6);
		S_sfx[i].singularity = singular;
		S_sfx[i].priority = 60;
		S_sfx[i].pitch = flags;
		S_sfx[i].volume = -1;
		S_sfx[i].lumpnum = LUMPERROR;
		S_sfx[i].skinsound = -1;
		S_sfx[i].usefulness = -1;

		/// \todo if precached load it here
		S_sfx[i].data = NULL;

		if (!skinsound)
			sfxfree++;

		return i;
	}
	CONS_Alert(CONS_WARNING, M_GetText("No more free sound slots\n"));
	return 0;
}

void S_RemoveSoundFx(sfxenum_t id)
{
	if (id >= sfx_freeslot0 && id <= sfx_lastskinsoundslot
		&& S_sfx[id].priority != 0)
	{
		S_sfx[id].lumpnum = LUMPERROR;
		I_FreeSfx(&S_sfx[id]);
		S_sfx[id].priority = 0;
	}
}
