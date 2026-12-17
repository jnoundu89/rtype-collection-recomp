/*
 * frontal : les textes du menu (voir textes.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/textes.h"

#include <stddef.h>

static int langue_courante;

static const char *const TEXTES[T_NOMBRE][2] = {
	[T_QUITTER] = { "Quitter", "Quit" },
	[T_PAUSE] = { "Pause", "Paused" },
	[T_OUI] = { "oui", "yes" },
	[T_NON] = { "non", "no" },
	[T_ECHELLE_FIDELE] = { "fidèle (4:3)", "faithful (4:3)" },
	[T_ECHELLE_ENTIERE] = { "entière", "integer" },
	[T_ECHELLE_ETIREE] = { "étirée", "stretched" },
	[T_LANGUE_NOM] = { "français", "English" },
	[T_ACT_HAUT] = { "Haut", "Up" },
	[T_ACT_BAS] = { "Bas", "Down" },
	[T_ACT_GAUCHE] = { "Gauche", "Left" },
	[T_ACT_DROITE] = { "Droite", "Right" },
	[T_ACT_PIECE] = { "Pièce", "Coin" },
	[T_ACT_DEPART] = { "Départ", "Start" },
	[T_ACT_MENU] = { "Menu", "Menu" },
	[T_ACT_PAUSE] = { "Pause", "Pause" },
	[T_ACT_PLEIN_ECRAN] = { "Plein écran", "Fullscreen" },
	[T_ACT_REINITIALISER] = { "Remise à zéro", "Reset" },
	[T_ACT_ECHELLE] = { "Échelle suivante", "Next scaling" },
	[T_ACT_SERVICE] = { "Bouton Service de la carte", "Board service button" },
	[T_ACT_DEBUG] = { "Barre de debug", "Debug bar" },
	[T_ACT_DEBUG_COURT] = { "Debug", "Debug" },
	[T_ACT_ECHELLE_COURT] = { "Échelle", "Scaling" },
	[T_ACT_SERVICE_COURT] = { "Service", "Service" },
	[T_ACT_TIR_AUTO] = { "Tir automatique (le bouton 1 répété)", "Autofire (button 1 repeated)" },
	[T_ACT_TIR_AUTO_COURT] = { "Tir auto", "Autofire" },
	[T_CADENCE_VALEUR] = { "%d%c%d coups par seconde", "%d%c%d shots per second" },
	[T_ACT_REMBOBINER] = { "Rembobiner (tenu : le jeu remonte le temps, 30 s au plus)",
		"Rewind (hold: the game goes back in time, 30 s at most)" },
	[T_ACT_REMBOBINER_COURT] = { "Rembobiner", "Rewind" },
	[T_REMBOBINAGE] = { "<< %d,%d s", "<< %d.%d s" },
	[T_ACT_MARQUER] = { "Marquer ce passage (retour éclair)", "Mark this passage (quick return)" },
	[T_ACT_MARQUER_COURT] = { "Marquer", "Mark" },
	[T_ACT_REVENIR] = { "Revenir au passage marqué (retour éclair)", "Back to the marked passage (quick return)" },
	[T_ACT_REVENIR_COURT] = { "Revenir", "Return" },
	[T_ORIGINE] = { "d'origine", "original" },
	[T_NIVEAU_N] = { "niveau %d", "level %d" },
	[T_NIVEAU_REPRISE] = { "niveau %d, reprise %d", "level %d, checkpoint %d" },
	[T_PASSAGE_MARQUE] = { "passage marqué", "passage marked" },
	[T_ESSAI_N] = { "essai %d, réussis %d", "try %d, made %d" },
	[T_LIEU_TOUR] = { "niveau %d, tour %d", "level %d, loop %d" },
	[T_SAUVEGARDE_FAITE] = { "sauvegardé (emplacement %d)", "saved (slot %d)" },
	[T_CHARGEMENT_FAIT] = { "chargé (emplacement %d)", "loaded (slot %d)" },
	[T_SAUVEGARDE_ATTENTE] = { "sauvegarde...", "saving..." },
	[T_SANS_PARTIE] = { "écran titre", "title screen" },
	/* lot F3, le temps */
	[T_VITESSE_VALEUR] = { "%d %%", "%d%%" },
	[T_ACT_ACCELERER] = { "Accélérer (tenu)", "Fast-forward (hold)" },
	[T_ACT_ACCELERER_COURT] = { "Accéléré", "Fast fwd" },
	[T_ACT_IMAGE_SUIVANTE] = { "Image suivante (en pause)", "Next frame (paused)" },
	[T_ACT_IMAGE_SUIVANTE_COURT] = { "Image +1", "Frame +1" },
	[T_ACT_PLUS_VITE] = { "Vitesse +25 %", "Speed +25%" },
	[T_ACT_PLUS_VITE_COURT] = { "Vitesse +", "Speed +" },
	[T_ACT_MOINS_VITE] = { "Vitesse -25 %", "Speed -25%" },
	[T_ACT_MOINS_VITE_COURT] = { "Vitesse -", "Speed -" },
	[T_VITESSE_MESSAGE] = { "vitesse %d %%", "speed %d%%" },
	[T_ACCELERE_MESSAGE] = { ">> %d %%", ">> %d%%" },
	/* lot F4, la présentation de l'image */
	[T_POUR_CENT] = { "%d %%", "%d%%" },
	[T_THEME_ORIGINE] = { "d'origine", "original" },
	[T_THEME_DEUTERANOPIE] = { "deutéranopie", "deuteranopia" },
	[T_THEME_PROTANOPIE] = { "protanopie", "protanopia" },
	[T_THEME_PHOSPHORE] = { "phosphore vert", "green phosphor" },
	[T_THEME_AMBRE] = { "ambre", "amber" },
	[T_DEGRES] = { "%d degrés", "%d degrees" },
	[T_PANNEAU_AUCUN] = { "rien", "nothing" },
	[T_PANNEAU_REFLET] = { "reflet", "reflection" },
	[T_PANNEAU_CADRE] = { "cadre", "frame" },
	[T_PANNEAU_INFOS] = { "infos de la partie", "game info" },
	[T_PANNEAU_OSCILLOSCOPE] = { "oscilloscope", "oscilloscope" },
	[T_ACT_SAUVER_RAPIDE] = { "Sauvegarde rapide", "Quick save" },
	[T_ACT_SAUVER_RAPIDE_COURT] = { "Sauv. rapide", "Quick save" },
	[T_ACT_CHARGER_RAPIDE] = { "Chargement rapide", "Quick load" },
	[T_ACT_CHARGER_RAPIDE_COURT] = { "Charg. rapide", "Quick load" },
	[T_ACT_EQUIPER] = { "Équipement instantané", "Instant power-up" },
	[T_ACT_EQUIPER_COURT] = { "Équiper", "Power up" },
	[T_ACT_VITESSE_VAISSEAU] = { "Vitesse du vaisseau", "Ship speed" },
	[T_ACT_VITESSE_VAISSEAU_COURT] = { "Vaisseau", "Ship speed" },
	[T_VITESSE_VAISSEAU] = { "Vitesse %s", "Speed %s" },
	[T_ACT_CAPTURE] = { "Capture d'écran", "Screenshot" },
	[T_ACT_CAPTURE_COURT] = { "Capture", "Screenshot" },
	[T_CAPTURE_FAITE] = { "Capture : %s", "Screenshot: %s" },
	[T_CAPTURE_RATEE] = { "Capture impossible", "Screenshot failed" },
	[T_MODE_PREPARATION] = { "Préparation...", "Getting ready..." },
	[T_GALERIE_VAINCU] = { "Galerie : %s, vaincu", "Gallery: %s, defeated" },
	[T_RAPIDE_SAUVE] = { "sauvegardé (rapide)", "saved (quick)" },
	[T_RAPIDE_CHARGE] = { "chargé (rapide)", "loaded (quick)" },
	[T_RAPIDE_VIDE] = { "rien à charger", "nothing to load" },
	[T_PAS_DE_PARTIE] = { "pas de partie en cours", "no game in progress" },
	[T_EQUIPE] = { "équipement au maximum", "fully powered up" },
	[T_LASER_SUIVANT] = { "laser suivant", "next laser" },
	[T_EQUIPE_ATTENTE] = { "dès que le vaisseau est prêt", "as soon as the ship is ready" },
	[T_MUET] = { "muet", "muted" },
	[T_DB] = { "%d dB", "%d dB" },
	[T_DB_BORNE] = { "0 dB (la borne)", "0 dB (arcade)" },
	[T_ROMS_INTRO] = { "Ce programme ne contient aucun fichier des jeux. Pour jouer, il faut vos propres ROM d'arcade, en "
		"fichiers ZIP au format de MAME. Un seul jeu suffit pour commencer.",
		"This program contains no game files. To play, you need your own arcade ROMs, as MAME ZIP files. One game is "
		"enough to start playing." },
	[T_ROMS_PRET] = { "Prêt", "Ready" },
	[T_ROMS_MANQUE] = { "Manquant", "Missing" },
	[T_ROMS_REFUSE] = { "Ne convient pas", "Not usable" },
	[T_ROMS_FICHIER] = { "Fichier attendu : %s.zip", "Expected file: %s.zip" },
	[T_ROMS_DEPOSER] = { "Déposez vos fichiers ZIP sur cette fenêtre, ou copiez-les dans un de ces dossiers puis "
		"choisissez « Chercher de nouveau » :", "Drag your ZIP files onto this window, or copy them to one of these "
		"folders and choose \"Search again\":" },
	[T_ROMS_DECK] = { "En mode Bureau, copiez vos fichiers ZIP dans un de ces dossiers, puis choisissez « Chercher de "
		"nouveau » :", "In Desktop Mode, copy your ZIP files to one of these folders, then choose \"Search again\":" },
	[T_ROMS_JOUER] = { "Jouer à %s", "Play %s" },
	[T_ROMS_CHERCHER] = { "Chercher de nouveau", "Search again" },
	[T_ROMS_ACCEPTE] = { "%s : %s est prêt.", "%s: %s is ready." },
	[T_ROMS_VERSION] = { "%s n'est pas la version attendue, ou il est incomplet.", "%s isn't the expected version, or it's "
		"incomplete." },
	[T_ROMS_INCONNU] = { "%s ne correspond à aucun de ces jeux.", "%s doesn't match any of these games." },
	[T_ROMS_TROUVE] = { "Nouvelles ROM trouvées.", "New ROMs found." },
	[T_ROMS_RIEN] = { "Aucune nouvelle ROM dans ces dossiers.", "No new ROMs in these folders." },
	[T_ROMS_ABSENTES] = { "Ses ROM manquent. A : les ajouter.", "ROMs missing. A: add them." },
};

void textes_langue(int langue)
{
	langue_courante = langue == 1 ? 1 : 0;
}

int textes_langue_courante(void)
{
	return langue_courante;
}

const char *T(int id)
{
	if (id < 0 || id >= T_NOMBRE || !TEXTES[id][langue_courante])
		return "?";
	return TEXTES[id][langue_courante];
}

const char *T2(const char *const textes[2])
{
	if (!textes)
		return "";
	return textes[langue_courante] ? textes[langue_courante] : (textes[0] ? textes[0] : "");
}

const char *TX(const char *francais, const char *anglais)
{
	return langue_courante ? anglais : francais;
}
