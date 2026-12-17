/*
 * irem-m72 : la synthèse du YM2151 (OPM), en C99 (voir ym2151_fm.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Source du comportement : le YM2151 de ymfm, d'Aaron Giles (BSD-3-Clause ; la copie de MAME 0.289 :
 * ymfm_opm.cpp, ymfm_fm.ipp, ymfm_fm.h, ymfm.h), qui est ce que MAME et nos jeux font entendre ; et, pour le sens
 * des registres et le câblage des algorithmes, le manuel d'application du YM2151. ymfm a été lu comme une
 * description ; aucune de ses lignes n'est reprise ici, l'organisation est la nôtre. Le banc
 * arcrecomp/irem/reference/banc_fm.cpp vérifie l'égalité échantillon par échantillon, et
 * arcrecomp/irem/reference/lignes_communes.py qu'aucune ligne n'est commune.
 *
 * La puce. Huit canaux de quatre opérateurs : M1, M2, C1 et C2, dont les registres sont rangés dans cet ordre
 * (opérateur n du registre 0x40 + n : M1 du canal c en c, M2 en 8 + c, C1 en 16 + c, C2 en 24 + c). Un échantillon
 * toutes les 64 périodes de l'horloge.
 *
 * Les tables.
 * - L'atténuation d'un quart de sinusoïde, 256 valeurs en 4.8 : round(-log2(sin((i + 0,5) × π / 512)) × 256). La
 *   moitié haute du quart se lit à l'envers ; le bit 9 de la phase donne le signe.
 * - Le volume d'une atténuation : 2^(-a) en mantisse de 10 bits plus le 1 implicite ; pour la partie fractionnaire f
 *   (8 bits), round((2^((255 - f) / 256) - 1) × 1024) | 0x400, décalé de 2 vers la gauche, puis vers la droite de
 *   la partie entière. Ces deux formules redonnent exactement les ROM de la puce (vérifié sur les 256 valeurs, avec
 *   au moins 3·10⁻⁴ de marge sur chaque arrondi).
 * - Le pas de phase de l'octave 7 pour chaque note et fraction, et le désaccord DT1 : des ROM de la puce qu'aucune
 *   formule ne redonne. Mesurés sur ymfm (arcrecomp/irem/reference/mesure_fm.cpp, par la phase d'un opérateur) et
 *   rangés ici comme données.
 * - L'incrément de l'enveloppe, par taux (0 à 63) et pas (0 à 7) : voir increment().
 *
 * La fréquence. Le code de touche KC (registre 0x28 : octave sur 3 bits, note sur 4 bits dont les valeurs 3, 7, 11 et
 * 15 sont des trous) et la fraction KF (registre 0x30, 6 bits hauts) font une note sur 13 bits. Sans les trous, la
 * note devient un rang de 0 à 767 dans l'octave (note - note / 4, puis la fraction) ; on y ajoute l'écart en 1/64 de
 * demi-ton : DT2 (0, 600, 781 ou 950 cents, soit 0, 384, 500 et 608) et la modulation de phase du LFO. Un rang hors
 * de l'octave change d'octave (la note 15 déborde ainsi sur l'octave suivante) ; sous l'octave 0, le pas le plus bas
 * de la table décalé de 7 ; au-dessus de l'octave 7, le plus haut. Le pas vaut celui de la table, décalé vers la
 * droite de (7 - octave), plus DT1 (selon le code de touche, les 5 bits hauts de KC ; DT1 4 à 7 sont les opposés de
 * 0 à 3), multiplié par MUL (MUL 0 compte pour 1/2). La phase est en 10.10 et avance de ce pas à chaque échantillon.
 *
 * L'enveloppe. Quatre états : attaque, déclin, soutien, relâche. Les taux sur 6 bits : AR × 2, D1R × 2, D2R × 2,
 * RR × 4 + 2, chacun augmenté de KC / 2^(3 - KS) (KS du registre 0x80) et borné à 63, sauf un taux nul qui reste nul.
 * Le niveau de soutien SL (4 bits, 15 compte pour 31) est à l'échelle de l'atténuation × 32.
 * - Un compteur avance à chaque échantillon ; ses deux bits bas comptent 1, 2, 3 puis passent à 0 en reportant :
 *   l'enveloppe marche un échantillon sur trois, quand ils sont nuls, avec le compteur des pas (les bits hauts).
 * - À chaque pas : l'attaque arrivée à 0 passe au déclin ; le déclin arrivé au niveau de soutien passe au soutien
 *   (tout de suite, le même pas). Puis, avec le taux de l'état : le compteur des pas, décalé de taux / 4 vers la
 *   gauche (sur 32 bits), doit avoir ses 11 bits bas nuls ; ses 3 bits suivants (à partir du bit 11, ou du bit
 *   taux / 4 s'il est plus grand) choisissent l'incrément. En attaque (taux inférieur à 62 seulement), l'atténuation
 *   descend de ⌈(atténuation + 1) × incrément / 16⌉ ; ailleurs, elle monte de l'incrément, bornée à 0x3FF.
 * - Le key on (registre 0x08 : canal en bits 0 à 2, puis M1, C1, M2, C2 en bits 3 à 6) n'est pris qu'à la préparation
 *   suivante (plus bas). Touche enfoncée : l'opérateur qui n'est pas déjà en attaque y passe, sa phase repart de 0, et
 *   un taux d'attaque de 62 ou 63 met l'atténuation à 0 sur-le-champ. Touche relâchée : le relâche.
 *
 * Le LFO et le bruit, à chaque échantillon, avant les opérateurs.
 * - Le bruit : un registre à décalage de 17 bits avance deux fois par échantillon (le nouveau bit vaut 1 + bit 17 +
 *   bit 14, pris après le décalage d'un mot de 32 bits qui garde le passé dans ses bits bas). Un compteur de 8 bits
 *   compare sa valeur à NFRQ inversé (registre 0x0F, 5 bits) avant d'avancer ; quand elle l'atteint, il repart de 0
 *   et le bit du bruit prend le bit 17. NE (bit 7 de 0x0F) remplace C2 du canal 7 par le bruit : le niveau de son
 *   enveloppe inversé, × 2, au signe du bit du bruit.
 * - Le LFO : un compteur de 32 bits avance de (16 + LFRQ % 16) × 2^(LFRQ / 16) ; le bit 1 du registre de test 0x01
 *   le tient à 0. Ses bits 22 à 29 sont la position (0 à 255) dans la forme (registre 0x1B, bits 0 et 1) :
 *   0 dent de scie (AM 255 - i, PM i), 1 carré (AM 255 puis 0, PM son opposé, 127 puis -128), 2 triangle
 *   (AM 2 × (255 - i) puis 2 × i sur 8 bits ; PM l'AM, inversé hors des quarts 1 et 3), 3 bruit : la case qui suit la
 *   position prend les 8 bits du registre du bruit (bits 17 à 24), qu'AM et PM lisent quand la position y arrive.
 *   PM est signé. AM × AMD / 128 et PM × PMD / 128 (arrondis vers le bas ; AMD et PMD partagent l'adresse 0x19,
 *   choisis par le bit 7). L'AM d'un canal est décalée selon AMS (0 : rien, puis × 1, × 2, × 4) et ne touche que les
 *   opérateurs qui l'acceptent (bit 7 de 0xA0) ; la PM d'un canal s'ajoute à l'écart de note selon PMS :
 *   PM / 32, / 16, / 8, / 4, / 2, × 2, × 4 (arrondis vers le bas).
 *
 * Le son d'un opérateur, pour une phase (10 bits) : rien si l'atténuation de son enveloppe passe 0x380 ; sinon
 * l'atténuation de la sinusoïde plus 4 × (enveloppe + AM + TL × 8, bornée à 0x3FF), en volume, au signe de la
 * sinusoïde (14 bits signés). Un canal, dans l'ordre M1, C1, M2, C2 : M1 se module lui-même par la somme de ses deux
 * sorties précédentes décalée de (10 - FB) (rien si FB vaut 0) ; les autres reçoivent la somme de leurs entrées de cet
 * échantillon, divisée par 2 (vers le bas), ajoutée à leur phase. Les algorithmes du manuel :
 *   0 : M1 → C1 → M2 → C2        1 : (M1 + C1) → M2 → C2      2 : (M1 + (C1 → M2)) → C2    3 : ((M1 → C1) + M2) → C2
 *   4 : (M1 → C1) + (M2 → C2)    5 : M1 → C1, M2 et C2 ; C1 + M2 + C2     6 : (M1 → C1) + M2 + C2    7 : la somme des 4
 * La sortie du canal (C2, puis plus M1, C1 et M2 s'ils sortent, bornés à 16 bits à chaque ajout) va à la sortie 0
 * (bit 6 du registre 0x20) et à la sortie 1 (bit 7). Un canal sans sortie calcule quand même M1, pour son retour.
 *
 * L'échantillon, dans l'ordre : la préparation s'il le faut ; le compteur de l'enveloppe ; le bruit et le LFO ; dans
 * chaque canal, les deux sorties précédentes de M1 avancent ; dans chaque opérateur, l'enveloppe (un échantillon sur
 * trois) puis la phase ; enfin le son des canaux, et le convertisseur.
 *
 * Ce que ymfm fait (et MAME fait entendre), que la vraie puce ne fait peut-être pas, et qu'on reproduit :
 * - la préparation : après toute écriture d'un registre, et sinon tous les 4 097 échantillons, chaque opérateur prend
 *   son key on ou son key off, et les canaux « actifs » sont relevés : un canal dont les quatre opérateurs sont en
 *   relâche avec une atténuation d'au moins 0x380 ne sonne plus (et ne calcule plus M1) jusqu'à la préparation
 *   suivante ;
 * - le convertisseur (le YM3012, extérieur à la puce) : la somme des canaux perd ses bits sous les 10 bits
 *   significatifs (mantisse sur 10 bits, exposant sur 3) ; hors des 16 bits, elle donne la borne, -32 768 ou 32 767,
 *   sans rien perdre d'autre ;
 * - la remise à zéro ne touche ni le compteur de l'enveloppe, ni le LFO, ni le bruit ;
 * - le mode CSM (bit 7 du registre 0x14) ne fait rien : dans ymfm, c'est la fin du minuteur A qui l'appliquerait, et
 *   nos jeux ne lui donnent pas de minuteur (ils sont dans src/ym2151.c). Aucun jeu d'ici ne l'utilise.
 */
#include "irem/ym2151_fm.h"

#include <math.h>
#include <string.h>

/* ---- les tables ---- */

static uint16_t sinus[256];               /* l'atténuation d'un quart de sinusoïde, 4.8 */
static uint16_t puissance[256];           /* (mantisse | 0x400) << 2, par partie fractionnaire de l'atténuation */
static int tables_faites;

static void faire_tables(void)
{
	const double pi = 3.14159265358979323846, ln2 = log(2.0);
	if (tables_faites)
		return;
	for (int i = 0; i < 256; i++)
	{
		sinus[i] = (uint16_t)floor(-log(sin((i + 0.5) * pi / 512.0)) / ln2 * 256.0 + 0.5);
		const unsigned m = (unsigned)floor((pow(2.0, (255 - i) / 256.0) - 1.0) * 1024.0 + 0.5);
		puissance[i] = (uint16_t)((m | 0x400u) << 2);
	}
	tables_faites = 1;
}

/* Le pas de phase de l'octave 7, par note (les 12 de l'octave, sans trou) puis par fraction (64) : mesuré par
 * arcrecomp/irem/reference/mesure_fm.cpp sur ymfm (MAME 0.289), par la phase d'un opérateur après 1 024 échantillons */
static const uint32_t PAS_DE_PHASE[768] = {
	41568, 41600, 41632, 41664, 41696, 41728, 41760, 41792, 41856, 41888, 41920, 41952, 42016, 42048, 42080, 42112,
	42176, 42208, 42240, 42272, 42304, 42336, 42368, 42400, 42464, 42496, 42528, 42560, 42624, 42656, 42688, 42720,
	42784, 42816, 42848, 42880, 42912, 42944, 42976, 43008, 43072, 43104, 43136, 43168, 43232, 43264, 43296, 43328,
	43392, 43424, 43456, 43488, 43552, 43584, 43616, 43648, 43712, 43744, 43776, 43808, 43872, 43904, 43936, 43968,
	44032, 44064, 44096, 44128, 44192, 44224, 44256, 44288, 44352, 44384, 44416, 44448, 44512, 44544, 44576, 44608,
	44672, 44704, 44736, 44768, 44832, 44864, 44896, 44928, 44992, 45024, 45056, 45088, 45152, 45184, 45216, 45248,
	45312, 45344, 45376, 45408, 45472, 45504, 45536, 45568, 45632, 45664, 45728, 45760, 45792, 45824, 45888, 45920,
	45984, 46016, 46048, 46080, 46144, 46176, 46208, 46240, 46304, 46336, 46368, 46400, 46464, 46496, 46528, 46560,
	46656, 46688, 46720, 46752, 46816, 46848, 46880, 46912, 46976, 47008, 47072, 47104, 47136, 47168, 47232, 47264,
	47328, 47360, 47392, 47424, 47488, 47520, 47552, 47584, 47648, 47680, 47744, 47776, 47808, 47840, 47904, 47936,
	48032, 48064, 48096, 48128, 48192, 48224, 48288, 48320, 48384, 48416, 48448, 48480, 48544, 48576, 48640, 48672,
	48736, 48768, 48800, 48832, 48896, 48928, 48992, 49024, 49088, 49120, 49152, 49184, 49248, 49280, 49344, 49376,
	49440, 49472, 49504, 49536, 49600, 49632, 49696, 49728, 49792, 49824, 49856, 49888, 49952, 49984, 50048, 50080,
	50144, 50176, 50208, 50240, 50304, 50336, 50400, 50432, 50496, 50528, 50560, 50592, 50656, 50688, 50752, 50784,
	50880, 50912, 50944, 50976, 51040, 51072, 51136, 51168, 51232, 51264, 51328, 51360, 51424, 51456, 51488, 51520,
	51616, 51648, 51680, 51712, 51776, 51808, 51872, 51904, 51968, 52000, 52064, 52096, 52160, 52192, 52224, 52256,
	52384, 52416, 52448, 52480, 52544, 52576, 52640, 52672, 52736, 52768, 52832, 52864, 52928, 52960, 52992, 53024,
	53120, 53152, 53216, 53248, 53312, 53344, 53408, 53440, 53504, 53536, 53600, 53632, 53696, 53728, 53792, 53824,
	53920, 53952, 54016, 54048, 54112, 54144, 54208, 54240, 54304, 54336, 54400, 54432, 54496, 54528, 54592, 54624,
	54688, 54720, 54784, 54816, 54880, 54912, 54976, 55008, 55072, 55104, 55168, 55200, 55264, 55296, 55360, 55392,
	55488, 55520, 55584, 55616, 55680, 55712, 55776, 55808, 55872, 55936, 55968, 56032, 56064, 56128, 56160, 56224,
	56288, 56320, 56384, 56416, 56480, 56512, 56576, 56608, 56672, 56736, 56768, 56832, 56864, 56928, 56960, 57024,
	57120, 57152, 57216, 57248, 57312, 57376, 57408, 57472, 57536, 57568, 57632, 57664, 57728, 57792, 57824, 57888,
	57952, 57984, 58048, 58080, 58144, 58208, 58240, 58304, 58368, 58400, 58464, 58496, 58560, 58624, 58656, 58720,
	58784, 58816, 58880, 58912, 58976, 59040, 59072, 59136, 59200, 59232, 59296, 59328, 59392, 59456, 59488, 59552,
	59648, 59680, 59744, 59776, 59840, 59904, 59936, 60000, 60064, 60128, 60160, 60224, 60288, 60320, 60384, 60416,
	60512, 60544, 60608, 60640, 60704, 60768, 60800, 60864, 60928, 60992, 61024, 61088, 61152, 61184, 61248, 61280,
	61376, 61408, 61472, 61536, 61600, 61632, 61696, 61760, 61824, 61856, 61920, 61984, 62048, 62080, 62144, 62208,
	62272, 62304, 62368, 62432, 62496, 62528, 62592, 62656, 62720, 62752, 62816, 62880, 62944, 62976, 63040, 63104,
	63200, 63232, 63296, 63360, 63424, 63456, 63520, 63584, 63648, 63680, 63744, 63808, 63872, 63904, 63968, 64032,
	64096, 64128, 64192, 64256, 64320, 64352, 64416, 64480, 64544, 64608, 64672, 64704, 64768, 64832, 64896, 64928,
	65024, 65056, 65120, 65184, 65248, 65312, 65376, 65408, 65504, 65536, 65600, 65664, 65728, 65792, 65856, 65888,
	65984, 66016, 66080, 66144, 66208, 66272, 66336, 66368, 66464, 66496, 66560, 66624, 66688, 66752, 66816, 66848,
	66944, 66976, 67040, 67104, 67168, 67232, 67296, 67328, 67424, 67456, 67520, 67584, 67648, 67712, 67776, 67808,
	67904, 67936, 68000, 68064, 68128, 68192, 68256, 68288, 68384, 68448, 68512, 68544, 68640, 68672, 68736, 68800,
	68896, 68928, 68992, 69056, 69120, 69184, 69248, 69280, 69376, 69440, 69504, 69536, 69632, 69664, 69728, 69792,
	69920, 69952, 70016, 70080, 70144, 70208, 70272, 70304, 70400, 70464, 70528, 70560, 70656, 70688, 70752, 70816,
	70912, 70976, 71040, 71104, 71136, 71232, 71264, 71360, 71424, 71488, 71552, 71616, 71648, 71744, 71776, 71872,
	71968, 72032, 72096, 72160, 72192, 72288, 72320, 72416, 72480, 72544, 72608, 72672, 72704, 72800, 72832, 72928,
	72992, 73056, 73120, 73184, 73216, 73312, 73344, 73440, 73504, 73568, 73632, 73696, 73728, 73824, 73856, 73952,
	74080, 74144, 74208, 74272, 74304, 74400, 74432, 74528, 74592, 74656, 74720, 74784, 74816, 74912, 74944, 75040,
	75136, 75200, 75264, 75328, 75360, 75456, 75488, 75584, 75648, 75712, 75776, 75840, 75872, 75968, 76000, 76096,
	76224, 76288, 76352, 76416, 76448, 76544, 76576, 76672, 76736, 76800, 76864, 76928, 77024, 77120, 77152, 77248,
	77344, 77408, 77472, 77536, 77568, 77664, 77696, 77792, 77856, 77920, 77984, 78048, 78144, 78240, 78272, 78368,
	78464, 78528, 78592, 78656, 78688, 78784, 78816, 78912, 78976, 79040, 79104, 79168, 79264, 79360, 79392, 79488,
	79616, 79680, 79744, 79808, 79840, 79936, 79968, 80064, 80128, 80192, 80256, 80320, 80416, 80512, 80544, 80640,
	80768, 80832, 80896, 80960, 80992, 81088, 81120, 81216, 81280, 81344, 81408, 81472, 81568, 81664, 81696, 81792,
	81952, 82016, 82080, 82144, 82176, 82272, 82304, 82400, 82464, 82528, 82592, 82656, 82752, 82848, 82880, 82976,
};

/* Le désaccord DT1, par code de touche (les 5 bits hauts de KC) et réglage 0 à 3 (4 à 7 en sont les opposés) : mesuré
 * par arcrecomp/irem/reference/mesure_fm.cpp sur ymfm (MAME 0.289), en pas de phase */
static const uint8_t DESACCORD[32][4] = {
	{ 0, 0, 1, 2 }, { 0, 0, 1, 2 }, { 0, 0, 1, 2 }, { 0, 0, 1, 2 },
	{ 0, 1, 2, 2 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 },
	{ 0, 1, 2, 4 }, { 0, 1, 3, 4 }, { 0, 1, 3, 4 }, { 0, 1, 3, 5 },
	{ 0, 2, 4, 5 }, { 0, 2, 4, 6 }, { 0, 2, 4, 6 }, { 0, 2, 5, 7 },
	{ 0, 2, 5, 8 }, { 0, 3, 6, 8 }, { 0, 3, 6, 9 }, { 0, 3, 7, 10 },
	{ 0, 4, 8, 11 }, { 0, 4, 8, 12 }, { 0, 4, 9, 13 }, { 0, 5, 10, 14 },
	{ 0, 5, 11, 16 }, { 0, 6, 12, 17 }, { 0, 6, 13, 19 }, { 0, 7, 14, 20 },
	{ 0, 8, 16, 22 }, { 0, 8, 16, 22 }, { 0, 8, 16, 22 }, { 0, 8, 16, 22 },
};

/* L'écart de DT2, en 1/64 de demi-ton : 0, 600, 781 et 950 cents (le manuel), × 64 / 100 arrondi */
static const int16_t ECART_DT2[4] = { 0, 384, 500, 608 };

/* Les algorithmes : les opérateurs dont la somme module C1, M2 et C2 (bit 0 : M1, bit 1 : C1, bit 2 : M2), et ceux
 * qui sortent en plus de C2 */
static const struct { uint8_t c1, m2, c2, sortie; } ALGORITHMES[8] = {
	{ 1, 2, 4, 0 },                       /* 0 : M1 → C1 → M2 → C2 */
	{ 0, 3, 4, 0 },                       /* 1 : (M1 + C1) → M2 → C2 */
	{ 0, 2, 5, 0 },                       /* 2 : (M1 + (C1 → M2)) → C2 */
	{ 1, 0, 6, 0 },                       /* 3 : ((M1 → C1) + M2) → C2 */
	{ 1, 0, 4, 2 },                       /* 4 : (M1 → C1) + (M2 → C2) */
	{ 1, 1, 1, 6 },                       /* 5 : M1 → C1, M2 et C2 ; C1 + M2 + C2 */
	{ 1, 0, 0, 6 },                       /* 6 : (M1 → C1) + M2 + C2 */
	{ 0, 0, 0, 7 },                       /* 7 : M1 + C1 + M2 + C2 */
};

/* L'incrément de l'enveloppe pour un taux (0 à 63) et un pas (0 à 7) : rien sous 2 ; puis un pas sur deux ; de 6 à 7,
 * trois sur quatre ; de 8 à 47, selon taux % 4 : 1 aux pas impairs, puis aux pas impairs et au pas 4, puis aux pas
 * non multiples de 4, puis à tous sauf le pas 0 ; de 48 à 59, 1 plus 1 aux mêmes pas sauf que taux % 4 = 1 ne garde
 * que les pas 3 et 7, le tout doublé tous les 4 taux ; 8 à partir de 60 */
static uint32_t increment(uint32_t taux, uint32_t pas)
{
	if (taux < 2)
		return 0;
	if (taux >= 60)
		return 8;
	if (taux >= 48)
	{
		uint32_t plus;
		switch (taux & 3)
		{
		case 0: plus = 0; break;
		case 1: plus = (pas & 3) == 3; break;
		case 2: plus = pas & 1; break;
		default: plus = (pas & 3) != 0; break;
		}
		return (1u + plus) << ((taux >> 2) - 12);
	}
	if (taux < 8)
		return taux < 6 ? (pas & 1) : ((pas & 3) != 0);
	switch (taux & 3)
	{
	case 0: return pas & 1;
	case 1: return (pas & 1) || pas == 4;
	case 2: return (pas & 3) != 0;
	default: return pas != 0;
	}
}

/* ---- calculs ---- */

/* v / 2^n arrondi vers le bas, pour un v négatif aussi */
static int32_t moitie(int32_t v, unsigned n)
{
	return v >= 0 ? v >> n : -1 - ((-1 - v) >> n);
}

static int32_t borner16(int32_t v)
{
	return v < -32768 ? -32768 : v > 32767 ? 32767 : v;
}

/* L'atténuation de la sinusoïde pour une phase de 10 bits, le bit 15 portant le signe */
static uint32_t attenuation_sinus(uint32_t phase)
{
	uint32_t i = phase & 0x3FFu;
	const uint32_t signe = (i & 0x200u) << 6;
	if (i & 0x100u)
		i = ~i;
	return sinus[i & 0xFFu] | signe;
}

static uint32_t volume_de(uint32_t attenuation)
{
	return (uint32_t)puissance[attenuation & 0xFFu] >> (attenuation >> 8);
}

/* Le pas de phase d'une note (13 bits) et d'un écart en 1/64 de demi-ton, avant DT1 et MUL */
static uint32_t pas_de_note(uint32_t note, int32_t ecart)
{
	uint32_t octave = (note >> 10) & 7u;
	const uint32_t code = (note >> 6) & 15u;
	int32_t rang = (int32_t)(((code - (code >> 2)) << 6) | (note & 63u)) + ecart;
	if (rang < 0)
	{
		/* une octave plus bas ; sous l'octave 0, le pas le plus bas de la table */
		rang += 768;
		if (octave > 0)
			octave--;
		else
			rang = 0;
	}
	else if (rang >= 768)
	{
		/* une ou deux octaves plus haut ; au-dessus de l'octave 7, le pas le plus haut */
		rang -= 768;
		octave++;
		if (rang >= 768)
		{
			rang -= 768;
			octave++;
		}
		if (octave > 7)
		{
			octave = 7;
			rang = 767;
		}
	}
	return PAS_DE_PHASE[rang] >> (7 - octave);
}

static int32_t desaccord(uint32_t dt1, uint32_t touche)
{
	const int32_t d = DESACCORD[touche & 31u][dt1 & 3u];
	return (dt1 & 4u) ? -d : d;
}

/* Le pas de phase d'un opérateur, avec la modulation de phase brute 'pm' du LFO */
static uint32_t calculer_pas(const m72_fm *fm, const m72_fm_operateur *o, unsigned n, int32_t pm)
{
	const unsigned canal = n & 7u, pms = (fm->registres[0x38 + canal] >> 4) & 7u;
	int32_t ecart = ECART_DT2[fm->registres[0xC0 + n] >> 6];
	if (pms)
		ecart += pms < 6 ? moitie(pm, 6 - pms) : pm * (int32_t)(1u << (pms - 5));
	const uint32_t pas = pas_de_note(o->note, ecart) + (uint32_t)(int32_t)o->desaccord;
	return (pas * o->multiple) >> 1;
}

static uint8_t taux_effectif(uint32_t brut, uint32_t ks)
{
	return (uint8_t)(brut == 0 ? 0 : brut + ks > 63 ? 63 : brut + ks);
}

/* Ce qui se déduit des registres pour l'opérateur n */
static void deduire(m72_fm *fm, unsigned n)
{
	m72_fm_operateur *o = &fm->operateurs[n];
	const uint8_t *r = fm->registres;
	const unsigned canal = n & 7u;
	o->note = (uint16_t)(((r[0x28 + canal] & 0x7Fu) << 6) | (r[0x30 + canal] >> 2));
	const uint32_t touche = o->note >> 8;
	o->desaccord = (int8_t)desaccord((r[0x40 + n] >> 4) & 7u, touche);
	const unsigned mul = r[0x40 + n] & 15u;
	o->multiple = (uint8_t)(mul ? 2 * mul : 1);
	o->dynamique = (uint8_t)((r[0x1A] & 0x7Fu) && ((r[0x38 + canal] >> 4) & 7u));
	o->pas = o->dynamique ? 0 : calculer_pas(fm, o, n, 0);
	o->niveau = (uint16_t)((r[0x60 + n] & 0x7Fu) << 3);
	const unsigned sl = r[0xE0 + n] >> 4;
	o->soutien = (uint16_t)((sl | ((sl + 1) & 0x10u)) << 5);
	const uint32_t ks = touche >> ((r[0x80 + n] >> 6) ^ 3u);
	o->taux[0] = 0;
	o->taux[M72_FM_ATTAQUE] = taux_effectif((r[0x80 + n] & 31u) * 2, ks);
	o->taux[M72_FM_DECLIN] = taux_effectif((r[0xA0 + n] & 31u) * 2, ks);
	o->taux[M72_FM_SOUTIEN] = taux_effectif((r[0xC0 + n] & 31u) * 2, ks);
	o->taux[M72_FM_RELACHE] = taux_effectif((r[0xE0 + n] & 15u) * 4 + 2, ks);
}

/* La préparation : ce qui se déduit des registres, les key on et key off écrits, et les canaux qui sonnent */
static void preparer(m72_fm *fm)
{
	uint8_t actifs = 0;
	for (unsigned n = 0; n < 32; n++)
	{
		m72_fm_operateur *o = &fm->operateurs[n];
		deduire(fm, n);
		const uint8_t touche = o->touche_ecrite != 0;
		if (touche != o->touche)
		{
			o->touche = touche;
			if (touche && o->etat != M72_FM_ATTAQUE)
			{
				o->etat = M72_FM_ATTAQUE;
				o->phase = 0;
				if (o->taux[M72_FM_ATTAQUE] >= 62)
					o->attenuation = 0;
			}
			else if (!touche && o->etat < M72_FM_RELACHE)
				o->etat = M72_FM_RELACHE;
		}
		if (o->etat != M72_FM_RELACHE || o->attenuation < 0x380)
			actifs |= (uint8_t)(1u << (n & 7u));
	}
	fm->actifs = actifs;
}

/* Un pas de l'enveloppe ; 'pas' : le compteur des pas */
static void enveloppe(m72_fm_operateur *o, uint32_t pas)
{
	if (o->etat == M72_FM_ATTAQUE && o->attenuation == 0)
		o->etat = M72_FM_DECLIN;
	if (o->etat == M72_FM_DECLIN && o->attenuation >= o->soutien)
		o->etat = M72_FM_SOUTIEN;
	const uint32_t taux = o->taux[o->etat], decalage = taux >> 2;
	const uint32_t compte = pas << decalage;
	if (compte & 0x7FFu)
		return;
	const uint32_t inc = increment(taux, (compte >> (decalage <= 11 ? 11 : decalage)) & 7u);
	if (o->etat == M72_FM_ATTAQUE)
	{
		if (taux < 62)
			o->attenuation = (uint16_t)(o->attenuation - (((uint32_t)o->attenuation + 1) * inc + 15) / 16);
	}
	else
	{
		uint32_t a = o->attenuation + inc;
		o->attenuation = (uint16_t)(a >= 0x400 ? 0x3FF : a);
	}
}

/* Le bruit et le LFO d'un échantillon ; rend la modulation de phase brute */
static int32_t lfo(m72_fm *fm)
{
	const uint8_t *r = fm->registres;
	const uint32_t nfrq = (r[0x0F] & 31u) ^ 31u;
	for (int k = 0; k < 2; k++)
	{
		fm->registre_bruit <<= 1;
		fm->registre_bruit |= ((fm->registre_bruit >> 17) ^ (fm->registre_bruit >> 14) ^ 1u) & 1u;
		const uint8_t c = fm->compteur_bruit++;
		if (c >= nfrq)
		{
			fm->compteur_bruit = 0;
			fm->bruit = (uint8_t)((fm->registre_bruit >> 17) & 1u);
		}
	}
	const uint32_t lfrq = r[0x18];
	fm->compteur_lfo += (16u | (lfrq & 15u)) << (lfrq >> 4);
	if (r[0x01] & 2u)
		fm->compteur_lfo = 0;
	const uint32_t i = (fm->compteur_lfo >> 22) & 0xFFu;
	fm->onde_bruit[(i + 1) & 0xFFu] = (uint8_t)(fm->registre_bruit >> 17);
	uint32_t am, pm;
	switch (r[0x1B] & 3u)
	{
	case 0: am = i ^ 0xFFu; pm = i; break;
	case 1: am = (i & 0x80u) ? 0 : 0xFFu; pm = am ^ 0x80u; break;
	case 2:
		am = ((i & 0x80u) ? i << 1 : (i ^ 0xFFu) << 1) & 0xFFu;
		pm = (i & 0x40u) ? am : (~am & 0xFFu);
		break;
	default: am = pm = fm->onde_bruit[i]; break;
	}
	fm->lfo_am = (uint8_t)((am * (r[0x19] & 0x7Fu)) >> 7);
	const int32_t pm_signe = pm >= 0x80u ? (int32_t)pm - 256 : (int32_t)pm;
	return moitie(pm_signe * (int32_t)(r[0x1A] & 0x7Fu), 7);
}

/* L'enveloppe d'un opérateur vue par le son : avec l'AM et le niveau total, bornée */
static uint32_t enveloppe_entendue(const m72_fm *fm, const m72_fm_operateur *o, unsigned n, uint32_t am)
{
	uint32_t e = o->attenuation;
	if (fm->registres[0xA0 + n] & 0x80u)
		e += am;
	e += o->niveau;
	return e > 0x3FFu ? 0x3FFu : e;
}

static int32_t son_operateur(const m72_fm *fm, unsigned n, uint32_t phase, uint32_t am)
{
	const m72_fm_operateur *o = &fm->operateurs[n];
	if (o->attenuation > 0x380)
		return 0;
	const uint32_t s = attenuation_sinus(phase);
	const int32_t v = (int32_t)volume_de((s & 0x7FFFu) + (enveloppe_entendue(fm, o, n, am) << 2));
	return (s & 0x8000u) ? -v : v;
}

/* Le son d'un canal, ajouté aux deux sorties */
static void son_canal(m72_fm *fm, unsigned c, int32_t *sortie)
{
	const uint8_t r20 = fm->registres[0x20 + c];
	const unsigned ams = fm->registres[0x38 + c] & 3u;
	const uint32_t am = ams ? (uint32_t)fm->lfo_am << (ams - 1) : 0;
	m72_fm_canal *canal = &fm->canaux[c];
	const unsigned m1 = c, c1 = 16 + c, m2 = 8 + c, c2 = 24 + c;
	const unsigned fb = (r20 >> 3) & 7u;
	const int32_t retour = fb ? moitie(canal->retour[0] + canal->retour[1], 10 - fb) : 0;
	int32_t v[3] = { 0, 0, 0 };
	v[0] = son_operateur(fm, m1, (fm->operateurs[m1].phase >> 10) + (uint32_t)retour, am);
	canal->retour_suivant = (int16_t)v[0];
	if ((r20 & 0xC0u) == 0)
		return;
	const unsigned algo = r20 & 7u;
#define ENTREE(masque) moitie(((masque) & 1 ? v[0] : 0) + ((masque) & 2 ? v[1] : 0) + ((masque) & 4 ? v[2] : 0), 1)
	v[1] = son_operateur(fm, c1, (fm->operateurs[c1].phase >> 10) + (uint32_t)ENTREE(ALGORITHMES[algo].c1), am);
	v[2] = son_operateur(fm, m2, (fm->operateurs[m2].phase >> 10) + (uint32_t)ENTREE(ALGORITHMES[algo].m2), am);
	int32_t s;
	if ((fm->registres[0x0F] & 0x80u) && c == 7)
	{
		const int32_t b = (int32_t)((enveloppe_entendue(fm, &fm->operateurs[c2], c2, am) ^ 0x3FFu) << 1);
		s = (fm->bruit & 1u) ? -b : b;
	}
	else
		s = son_operateur(fm, c2, (fm->operateurs[c2].phase >> 10) + (uint32_t)ENTREE(ALGORITHMES[algo].c2), am);
#undef ENTREE
	for (int k = 0; k < 3; k++)
		if (ALGORITHMES[algo].sortie & (1u << k))
			s = borner16(s + v[k]);
	if (r20 & 0x40u)
		sortie[0] += s;
	if (r20 & 0x80u)
		sortie[1] += s;
}

/* Le convertisseur : hors des 16 bits, la borne telle quelle ; sinon les bits sous les 10 significatifs perdus (vers
 * le bas) */
static int32_t convertir(int32_t v)
{
	if (v < -32768 || v > 32767)
		return borner16(v);
	uint32_t grandeur = v < 0 ? (uint32_t)(-1 - v) : (uint32_t)v;
	unsigned perdus = 0;
	while (grandeur >= 512u)
	{
		grandeur >>= 1;
		perdus++;
	}
	return v - (int32_t)((uint32_t)v & ((1u << perdus) - 1u));
}

/* ---- l'interface ---- */

void m72_fm_reinitialiser(m72_fm *fm)
{
	faire_tables();
	memset(fm->registres, 0, sizeof(fm->registres));
	for (int c = 0; c < 8; c++)
		fm->registres[0x20 + c] = 0xC0;
	memset(fm->canaux, 0, sizeof(fm->canaux));
	for (int n = 0; n < 32; n++)
	{
		m72_fm_operateur *o = &fm->operateurs[n];
		o->phase = 0;
		o->attenuation = 0x3FF;
		o->etat = M72_FM_RELACHE;
		o->touche = o->touche_ecrite = 0;
	}
	fm->a_preparer = 1;
}

void m72_fm_initialiser(m72_fm *fm)
{
	memset(fm, 0, sizeof(*fm));
	fm->registre_bruit = 1;
	fm->actifs = 0xFF;
	m72_fm_reinitialiser(fm);
	for (unsigned n = 0; n < 32; n++)
		deduire(fm, n);
}

void m72_fm_ecrire(m72_fm *fm, uint32_t decalage, uint8_t donnee)
{
	if (!(decalage & 1u))
	{
		fm->adresse = donnee;
		return;
	}
	const uint8_t a = fm->adresse;
	fm->a_preparer = 1;
	if (a == 0x19)
		fm->registres[0x19 + (donnee >> 7)] = donnee;
	else if (a != 0x1A)
		fm->registres[a] = donnee;
	if (a == 0x08)
	{
		/* bits 3 à 6 : M1, C1, M2, C2 */
		static const uint8_t OPERATEUR[4] = { 0, 16, 8, 24 };
		const unsigned canal = donnee & 7u;
		for (int k = 0; k < 4; k++)
			fm->operateurs[OPERATEUR[k] + canal].touche_ecrite = (uint8_t)((donnee >> (3 + k)) & 1u);
	}
}

void m72_fm_generer(m72_fm *fm, int32_t *sortie, size_t n)
{
	for (size_t e = 0; e < n; e++)
	{
		int preparation = fm->a_preparer;
		if (!preparation)
			preparation = fm->depuis_preparation++ >= 4096;
		if (preparation)
		{
			preparer(fm);
			fm->a_preparer = 0;
			fm->depuis_preparation = 0;
		}
		if ((++fm->compteur_enveloppe & 3u) == 3u)
			fm->compteur_enveloppe++;
		const int32_t pm = lfo(fm);
		for (int c = 0; c < 8; c++)
		{
			m72_fm_canal *canal = &fm->canaux[c];
			canal->retour[0] = canal->retour[1];
			canal->retour[1] = canal->retour_suivant;
		}
		const int pas_enveloppe = (fm->compteur_enveloppe & 3u) == 0;
		for (unsigned k = 0; k < 32; k++)
		{
			m72_fm_operateur *o = &fm->operateurs[k];
			if (pas_enveloppe)
				enveloppe(o, fm->compteur_enveloppe >> 2);
			o->phase += o->dynamique ? calculer_pas(fm, o, k, pm) : o->pas;
		}
		int32_t s[2] = { 0, 0 };
		for (unsigned c = 0; c < 8; c++)
			if (fm->actifs & (1u << c))
				son_canal(fm, c, s);
		sortie[2 * e] = convertir(s[0]);
		sortie[2 * e + 1] = convertir(s[1]);
	}
}

uint32_t m72_fm_frequence(uint32_t horloge)
{
	return horloge / 64u;
}

/* ---- l'état sur disque ---- */

#define TAILLE_DISQUE (4u + 256u + 1u + 4u + 4u + 4u + 3u + 256u + 1u + 1u + 4u + 8u * 6u + 32u * 9u)

static uint8_t *poser(uint8_t *p, uint32_t v, int octets)
{
	for (int k = 0; k < octets; k++)
		*p++ = (uint8_t)(v >> (8 * k));
	return p;
}

static uint32_t prendre(const uint8_t **p, int octets)
{
	uint32_t v = 0;
	for (int k = 0; k < octets; k++)
		v |= (uint32_t)(*(*p)++) << (8 * k);
	return v;
}

size_t m72_fm_disque_ecrire(const m72_fm *fm, uint8_t *tampon, size_t taille)
{
	if (!tampon)
		return TAILLE_DISQUE;
	if (taille < TAILLE_DISQUE)
		return 0;
	uint8_t *p = tampon;
	memcpy(p, "OPM1", 4);
	p += 4;
	memcpy(p, fm->registres, 256);
	p += 256;
	*p++ = fm->adresse;
	p = poser(p, fm->compteur_enveloppe, 4);
	p = poser(p, fm->compteur_lfo, 4);
	p = poser(p, fm->registre_bruit, 4);
	*p++ = fm->compteur_bruit;
	*p++ = fm->bruit;
	*p++ = fm->lfo_am;
	memcpy(p, fm->onde_bruit, 256);
	p += 256;
	*p++ = fm->actifs;
	*p++ = fm->a_preparer;
	p = poser(p, fm->depuis_preparation, 4);
	for (int c = 0; c < 8; c++)
	{
		p = poser(p, (uint16_t)fm->canaux[c].retour[0], 2);
		p = poser(p, (uint16_t)fm->canaux[c].retour[1], 2);
		p = poser(p, (uint16_t)fm->canaux[c].retour_suivant, 2);
	}
	for (int n = 0; n < 32; n++)
	{
		const m72_fm_operateur *o = &fm->operateurs[n];
		p = poser(p, o->phase, 4);
		p = poser(p, o->attenuation, 2);
		*p++ = o->etat;
		*p++ = o->touche;
		*p++ = o->touche_ecrite;
	}
	return TAILLE_DISQUE;
}

static int16_t signe16(uint32_t v)
{
	return (int16_t)(v >= 0x8000u ? (int32_t)v - 0x10000 : (int32_t)v);
}

int m72_fm_disque_lire(m72_fm *fm, const uint8_t *octets, size_t taille)
{
	if (taille != TAILLE_DISQUE || memcmp(octets, "OPM1", 4) != 0)
		return -1;
	faire_tables();
	const uint8_t *p = octets + 4;
	memcpy(fm->registres, p, 256);
	p += 256;
	fm->adresse = *p++;
	fm->compteur_enveloppe = prendre(&p, 4);
	fm->compteur_lfo = prendre(&p, 4);
	fm->registre_bruit = prendre(&p, 4);
	fm->compteur_bruit = *p++;
	fm->bruit = *p++;
	fm->lfo_am = *p++;
	memcpy(fm->onde_bruit, p, 256);
	p += 256;
	fm->actifs = *p++;
	fm->a_preparer = *p++;
	fm->depuis_preparation = prendre(&p, 4);
	for (int c = 0; c < 8; c++)
	{
		fm->canaux[c].retour[0] = signe16(prendre(&p, 2));
		fm->canaux[c].retour[1] = signe16(prendre(&p, 2));
		fm->canaux[c].retour_suivant = signe16(prendre(&p, 2));
	}
	for (unsigned n = 0; n < 32; n++)
	{
		m72_fm_operateur *o = &fm->operateurs[n];
		o->phase = prendre(&p, 4);
		o->attenuation = (uint16_t)prendre(&p, 2);
		o->etat = *p++;
		o->touche = *p++;
		o->touche_ecrite = *p++;
		deduire(fm, n);
	}
	return 0;
}

int m72_fm_lire_ymfm(m72_fm *fm, const uint8_t *octets, size_t taille)
{
	/* save_restore de ymfm : le moteur (compteur de l'enveloppe, puis 7 octets des minuteurs et de l'état, sans effet
	 * sur le son), les registres (LFO, AM, registre et compteur du bruit, bit du bruit, un octet inutilisé, les 256
	 * registres), les 8 canaux (trois mots signés), les 32 opérateurs (phase, atténuation, état, un octet SSG-EG
	 * inutilisé par l'OPM, touche, touche écrite), l'adresse ; puis les canaux actifs, modifiés et le compte des
	 * préparations (32 bits chacun), et l'onde « bruit » du LFO (256 mots, ses deux octets égaux) */
	if (taille != M72_FM_TAILLE_YMFM)
		return -1;
	faire_tables();
	memset(fm, 0, sizeof(*fm));
	const uint8_t *p = octets;
	fm->compteur_enveloppe = prendre(&p, 4);
	p += 7;
	fm->compteur_lfo = prendre(&p, 4);
	fm->lfo_am = *p++;
	fm->registre_bruit = prendre(&p, 4);
	fm->compteur_bruit = *p++;
	fm->bruit = *p++;
	p++;
	memcpy(fm->registres, p, 256);
	p += 256;
	for (int c = 0; c < 8; c++)
	{
		fm->canaux[c].retour[0] = signe16(prendre(&p, 2));
		fm->canaux[c].retour[1] = signe16(prendre(&p, 2));
		fm->canaux[c].retour_suivant = signe16(prendre(&p, 2));
	}
	for (int n = 0; n < 32; n++)
	{
		m72_fm_operateur *o = &fm->operateurs[n];
		o->phase = prendre(&p, 4);
		o->attenuation = (uint16_t)prendre(&p, 2);
		o->etat = *p++;
		p++;
		o->touche = *p++;
		o->touche_ecrite = *p++ != 0;
		if (o->etat < M72_FM_ATTAQUE || o->etat > M72_FM_RELACHE)
			return -1;
	}
	fm->adresse = *p++;
	fm->actifs = (uint8_t)prendre(&p, 4);
	fm->a_preparer = prendre(&p, 4) != 0;
	fm->depuis_preparation = prendre(&p, 4);
	for (int i = 0; i < 256; i++, p += 2)
		fm->onde_bruit[i] = p[0];
	for (unsigned n = 0; n < 32; n++)
		deduire(fm, n);
	return 0;
}

/* ---- pour le banc ---- */

int32_t m72_fm_table(int quelle, int32_t indice)
{
	faire_tables();
	switch (quelle)
	{
	case 0: return (int32_t)attenuation_sinus((uint32_t)indice);
	case 1: return (int32_t)volume_de((uint32_t)indice);
	case 2: return (int32_t)increment((uint32_t)indice >> 3, (uint32_t)indice & 7u);
	case 3: return (int32_t)pas_de_note((uint32_t)indice & 0x1FFFu, moitie(indice, 16));
	case 4: return desaccord((uint32_t)indice >> 5, (uint32_t)indice & 31u);
	default: return 0;
	}
}
