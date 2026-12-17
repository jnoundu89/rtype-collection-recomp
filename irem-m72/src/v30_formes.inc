/*
 * irem-m72 : les formes de l'interpréteur V30 de secours, écrites par arcrecomp/v30/interprete.py depuis le lift
 * (v30/lift.py) en mode gabarit. Ne pas modifier à la main : relancer le générateur (et --verifier).
 * Inclus par src/v30.c, qui définit vi, V30I_* et les fonctions v30i_*. Aucun octet de ROM ici.
 */

static void v30i_f0(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t1_left + t2_right);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f1(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f2(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f3(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f4(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f5(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_sum = (uint32_t)(uint16_t)(t1_left + t2_right);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f6(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f7(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f8(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f9(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + t3_right);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f10(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t1_left + t2_right);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f11(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f12(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f13(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f14(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint8_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f15(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_sum = (uint32_t)(uint16_t)(t1_left + t2_right);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f16(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f17(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f18(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f19(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t3_left + t2_rm);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f20(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_sum = (uint32_t)(uint8_t)(t1_left + (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_sum));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t2_sum));
	V30_CYCLES_G(0x4u);
}

static void v30i_f21(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_sum = (uint32_t)(uint16_t)(t1_left + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_sum)));
	v30.aw = (uint16_t)(t2_sum);
	V30_CYCLES_G(0x4u);
}

static void v30i_f22(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ds1));
	V30_CYCLES_G(0x8u);
}

static void v30i_f23(void)
{
	const uint32_t t1_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ds1 = (uint16_t)(t1_segment);
	V30_CYCLES_G(0x8u);
}

static void v30i_f24(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_or = (t1_left | t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_or));
	V30_CYCLES_G(0x2u);
}

static void v30i_f25(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0x10u);
}

static void v30i_f26(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0x10u);
}

static void v30i_f27(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0x10u);
}

static void v30i_f28(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0x10u);
}

static void v30i_f29(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_or = (t1_left | t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_or)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_or));
	V30_CYCLES_G(0x2u);
}

static void v30i_f30(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f31(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f32(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f33(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t2_rm | t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f34(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_or = (t1_left | t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_or));
	V30_CYCLES_G(0x2u);
}

static void v30i_f35(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0xBu);
}

static void v30i_f36(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0xBu);
}

static void v30i_f37(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0xBu);
}

static void v30i_f38(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_or));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_or));
	V30_CYCLES_G(0xBu);
}

static void v30i_f39(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_or = (t1_left | t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_or)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_or));
	V30_CYCLES_G(0x2u);
}

static void v30i_f40(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f41(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f42(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f43(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_or = (t3_left | t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_or));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f44(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_or = (t1_left | (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_or));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t2_or));
	V30_CYCLES_G(0x4u);
}

static void v30i_f45(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_or = (t1_left | ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_or)));
	v30.aw = (uint16_t)(t2_or);
	V30_CYCLES_G(0x4u);
}

static void v30i_f46(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ps));
	V30_CYCLES_G(0x8u);
}

static void v30i_f47(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left + t2_right)) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f48(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f49(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f50(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f51(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0x10u);
}

static void v30i_f52(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left + t2_right)) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f53(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f54(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f55(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f56(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + t3_right)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f57(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left + t2_right)) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f58(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f59(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f60(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f61(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_sum));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_sum));
	V30_CYCLES_G(0xBu);
}

static void v30i_f62(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left + t2_right)) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_sum));
	V30_CYCLES_G(0x2u);
}

static void v30i_f63(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f64(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f65(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f66(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left + t2_rm)) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_sum));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f67(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left + (((uint32_t)vi.o[0]) & 0xFFu))) + t2_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t3_sum));
	V30_CYCLES_G(0x4u);
}

static void v30i_f68(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) + t2_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_sum)));
	v30.aw = (uint16_t)(t3_sum);
	V30_CYCLES_G(0x4u);
}

static void v30i_f69(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ss));
	V30_CYCLES_G(0x8u);
}

static void v30i_f70(void)
{
	const uint32_t t1_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ss = (uint16_t)(t1_segment);
	V30_CYCLES_G(0x8u);
}

static void v30i_f71(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left - t2_right)) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f72(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f73(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f74(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f75(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f76(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left - t2_right)) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f77(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f78(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f79(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f80(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - t3_right)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f81(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left - t2_right)) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f82(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f83(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f84(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f85(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t5_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t5_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t5_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f86(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left - t2_right)) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f87(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f88(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f89(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f90(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t3_left - t2_rm)) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t5_difference));
	const uint32_t t6_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f91(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu))) - t2_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t3_difference));
	V30_CYCLES_G(0x4u);
}

static void v30i_f92(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) - t2_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30.aw = (uint16_t)(t3_difference);
	V30_CYCLES_G(0x4u);
}

static void v30i_f93(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ds0));
	V30_CYCLES_G(0x8u);
}

static void v30i_f94(void)
{
	const uint32_t t1_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ds0 = (uint16_t)(t1_segment);
	V30_CYCLES_G(0x8u);
}

static void v30i_f95(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_and));
	V30_CYCLES_G(0x2u);
}

static void v30i_f96(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0x10u);
}

static void v30i_f97(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0x10u);
}

static void v30i_f98(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0x10u);
}

static void v30i_f99(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0x10u);
}

static void v30i_f100(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_and));
	V30_CYCLES_G(0x2u);
}

static void v30i_f101(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f102(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f103(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f104(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f105(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_and));
	V30_CYCLES_G(0x2u);
}

static void v30i_f106(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f107(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f108(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f109(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f110(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_and));
	V30_CYCLES_G(0x2u);
}

static void v30i_f111(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f112(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f113(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f114(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t3_left & t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_and));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f115(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_and = (t1_left & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_and));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t2_and));
	V30_CYCLES_G(0x4u);
}

static void v30i_f116(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_and = (t1_left & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_and)));
	v30.aw = (uint16_t)(t2_and);
	V30_CYCLES_G(0x4u);
}

static void v30i_f117(void)
{
	const uint32_t t1_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_ac = v30.ac;
	const uint32_t t3_cy = v30.cy;
	const uint32_t t4_adj4a = v30_h_adj4a(t1_al, t2_ac, t3_cy);
	v30.cy = (uint8_t)(v30_h_adj4a_cy(t1_al, t2_ac, t3_cy));
	v30.ac = (uint8_t)(v30_h_adj4a_ac(t1_al, t2_ac, t3_cy));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t4_adj4a));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_adj4a, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_adj4a == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_adj4a));
	V30_CYCLES_G(0x3u);
}

static void v30i_f118(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f119(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f120(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f121(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f122(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0x10u);
}

static void v30i_f123(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f124(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f125(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f126(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f127(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f128(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f129(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f130(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f131(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f132(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f133(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f134(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f135(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f136(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f137(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_difference));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f138(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_difference = (uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_difference));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t2_difference));
	V30_CYCLES_G(0x4u);
}

static void v30i_f139(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
	v30.aw = (uint16_t)(t2_difference);
	V30_CYCLES_G(0x4u);
}

static void v30i_f140(void)
{
	const uint32_t t1_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_ac = v30.ac;
	const uint32_t t3_cy = v30.cy;
	const uint32_t t4_adj4s = v30_h_adj4s(t1_al, t2_ac, t3_cy);
	v30.cy = (uint8_t)(v30_h_adj4s_cy(t1_al, t2_ac, t3_cy));
	v30.ac = (uint8_t)(v30_h_adj4s_ac(t1_al, t2_ac, t3_cy));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t4_adj4s));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_adj4s, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_adj4s == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_adj4s));
	V30_CYCLES_G(0x3u);
}

static void v30i_f141(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_xor = (t1_left ^ t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_xor));
	V30_CYCLES_G(0x2u);
}

static void v30i_f142(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0x10u);
}

static void v30i_f143(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0x10u);
}

static void v30i_f144(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0x10u);
}

static void v30i_f145(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0x10u);
}

static void v30i_f146(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_xor = (t1_left ^ t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_xor)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_xor));
	V30_CYCLES_G(0x2u);
}

static void v30i_f147(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f148(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f149(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f150(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t2_rm ^ t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f151(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_xor = (t1_left ^ t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_xor));
	V30_CYCLES_G(0x2u);
}

static void v30i_f152(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0xBu);
}

static void v30i_f153(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0xBu);
}

static void v30i_f154(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0xBu);
}

static void v30i_f155(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_xor));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t4_xor));
	V30_CYCLES_G(0xBu);
}

static void v30i_f156(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_xor = (t1_left ^ t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_xor)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_xor));
	V30_CYCLES_G(0x2u);
}

static void v30i_f157(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f158(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f159(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f160(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_xor = (t3_left ^ t2_rm);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t4_xor));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f161(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_xor = (t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_xor));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t2_xor));
	V30_CYCLES_G(0x4u);
}

static void v30i_f162(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_xor = (t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_xor)));
	v30.aw = (uint16_t)(t2_xor);
	V30_CYCLES_G(0x4u);
}

static void v30i_f163(void)
{
	const uint32_t t1_aw = v30.aw;
	const uint32_t t2_ac = v30.ac;
	const uint32_t t3_adjba = v30_h_adjba(t1_aw, t2_ac);
	const uint32_t t4_adjusted = v30_h_adjba_cy(t1_aw, t2_ac);
	v30.ac = (uint8_t)(t4_adjusted);
	v30.cy = (uint8_t)(t4_adjusted);
	v30.aw = (uint16_t)(t3_adjba);
	V30_CYCLES_G(0x7u);
}

static void v30i_f164(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f165(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f166(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f167(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f168(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f169(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	V30_CYCLES_G(0x2u);
}

static void v30i_f170(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f171(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f172(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f173(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - t3_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, t3_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, t3_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ t3_right)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f174(void)
{
	const uint32_t t1_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_CYCLES_G(0x2u);
}

static void v30i_f175(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f176(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f177(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f178(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint8_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub8(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_CYCLES_G(0xBu);
}

static void v30i_f179(void)
{
	const uint32_t t1_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t1_left - t2_right);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, t2_right, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, t2_right, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ t2_right)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	V30_CYCLES_G(0x2u);
}

static void v30i_f180(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f181(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f182(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f183(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_left = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t3_left - t2_rm);
	v30.cy = (uint8_t)(v30_carry_sub16(t3_left, t2_rm, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t3_left, t2_rm, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_left ^ t2_rm)) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f184(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_difference = (uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_difference));
	V30_CYCLES_G(0x4u);
}

static void v30i_f185(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f186(void)
{
	const uint32_t t1_aw = v30.aw;
	const uint32_t t2_ac = v30.ac;
	const uint32_t t3_adjbs = v30_h_adjbs(t1_aw, t2_ac);
	const uint32_t t4_adjusted = v30_h_adjbs_cy(t1_aw, t2_ac);
	v30.ac = (uint8_t)(t4_adjusted);
	v30.cy = (uint8_t)(t4_adjusted);
	v30.aw = (uint16_t)(t3_adjbs);
	V30_CYCLES_G(0x7u);
}

static void v30i_f187(void)
{
	const uint32_t t1_value = v30.aw;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.aw = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f188(void)
{
	const uint32_t t1_value = v30.cw;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.cw = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f189(void)
{
	const uint32_t t1_value = v30.dw;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.dw = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f190(void)
{
	const uint32_t t1_value = v30.bw;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.bw = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f191(void)
{
	const uint32_t t1_value = v30.sp;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.sp = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f192(void)
{
	const uint32_t t1_value = v30.bp;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.bp = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f193(void)
{
	const uint32_t t1_value = v30.ix;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.ix = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f194(void)
{
	const uint32_t t1_value = v30.iy;
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30.iy = (uint16_t)(t2_inc);
	V30_CYCLES_G(0x2u);
}

static void v30i_f195(void)
{
	const uint32_t t1_value = v30.aw;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.aw = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f196(void)
{
	const uint32_t t1_value = v30.cw;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.cw = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f197(void)
{
	const uint32_t t1_value = v30.dw;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.dw = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f198(void)
{
	const uint32_t t1_value = v30.bw;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.bw = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f199(void)
{
	const uint32_t t1_value = v30.sp;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.sp = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f200(void)
{
	const uint32_t t1_value = v30.bp;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.bp = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f201(void)
{
	const uint32_t t1_value = v30.ix;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.ix = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f202(void)
{
	const uint32_t t1_value = v30.iy;
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30.iy = (uint16_t)(t2_dec);
	V30_CYCLES_G(0x2u);
}

static void v30i_f203(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.aw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f204(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.cw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f205(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.dw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f206(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.bw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f207(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.sp));
	V30_CYCLES_G(0x8u);
}

static void v30i_f208(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.bp));
	V30_CYCLES_G(0x8u);
}

static void v30i_f209(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ix));
	V30_CYCLES_G(0x8u);
}

static void v30i_f210(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.iy));
	V30_CYCLES_G(0x8u);
}

static void v30i_f211(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.aw = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f212(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.cw = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f213(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.dw = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f214(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.bw = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f215(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.sp = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f216(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.bp = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f217(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ix = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f218(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.iy = (uint16_t)(t1_value);
	V30_CYCLES_G(0x8u);
}

static void v30i_f219(void)
{
	const uint32_t t1_sp = v30.sp;
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.aw));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.cw));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.dw));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.bw));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t1_sp));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.bp));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ix));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.iy));
	V30_CYCLES_G(0x23u);
}

static void v30i_f220(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.iy = (uint16_t)(t1_value);
	const uint32_t t2_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ix = (uint16_t)(t2_value);
	const uint32_t t3_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.bp = (uint16_t)(t3_value);
	const uint32_t t4_skipped = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t5_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.bw = (uint16_t)(t5_value);
	const uint32_t t6_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.dw = (uint16_t)(t6_value);
	const uint32_t t7_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.cw = (uint16_t)(t7_value);
	const uint32_t t8_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.aw = (uint16_t)(t8_value);
	V30_CYCLES_G(0x2Bu);
	(void)t4_skipped;
}

static void v30i_f221(void)
{
	const uint32_t t1_low = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_next = V30_LIRE16(((uint32_t)(((uint32_t)(v30.ea) & 0xF0000u)) | ((uint32_t)((uint32_t)((uint32_t)(v30.ea) + 0x2u)) & 0xFFFFu)));
	const uint32_t t3_index = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	if (((uint32_t)((uint32_t)(t3_index < t1_low)) | (uint32_t)(t2_next < t3_index))) v30i_interruption((uint8_t)(0x5u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
}

static void v30i_f222(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_low = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	const uint32_t t4_index = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	if (((uint32_t)((uint32_t)(t4_index < t2_low)) | (uint32_t)(t3_next < t4_index))) v30i_interruption((uint8_t)(0x5u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
}

static void v30i_f223(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_low = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	const uint32_t t4_index = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	if (((uint32_t)((uint32_t)(t4_index < t2_low)) | (uint32_t)(t3_next < t4_index))) v30i_interruption((uint8_t)(0x5u), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
}

static void v30i_f224(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_low = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	const uint32_t t4_index = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	if (((uint32_t)((uint32_t)(t4_index < t2_low)) | (uint32_t)(t3_next < t4_index))) v30i_interruption((uint8_t)(0x5u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
}

static void v30i_f225(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_low = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	const uint32_t t4_index = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	if (((uint32_t)((uint32_t)(t4_index < t2_low)) | (uint32_t)(t3_next < t4_index))) v30i_interruption((uint8_t)(0x5u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
}

static void v30i_f226(void)
{
	V30_CYCLES_G(0xAu);
}

static void v30i_f227(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	const uint32_t t1_cycles = ((((v30.sp) & 1u)) ? 0xCu : 0x8u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f228(void)
{
	const uint32_t t1_multiplicand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t1_multiplicand))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t2_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t2_product)))));
	v30.ov = (uint8_t)((uint32_t)(t2_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t2_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t2_product)));
	V30_CYCLES_G(0x2Au);
}

static void v30i_f229(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x30u);
}

static void v30i_f230(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x30u);
}

static void v30i_f231(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x30u);
}

static void v30i_f232(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x30u);
}

static void v30i_f233(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t1_cycles = ((((v30.sp) & 1u)) ? 0xBu : 0x7u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f234(void)
{
	const uint32_t t1_multiplicand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t1_multiplicand))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t2_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t2_product)))));
	v30.ov = (uint8_t)((uint32_t)(t2_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t2_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t2_product)));
	V30_CYCLES_G(0x22u);
}

static void v30i_f235(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x28u);
}

static void v30i_f236(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x28u);
}

static void v30i_f237(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x28u);
}

static void v30i_f238(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	v30.cy = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30.ov = (uint8_t)((uint32_t)(t3_product != (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_product)))));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(t3_product)));
	V30_CYCLES_G(0x28u);
}

static void v30i_f239(void)
{
	V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)V30_ENTREE8(v30.dw));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x8u);
}

static void v30i_f240(void)
{
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)V30_ENTREE16(v30.dw));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	V30_CYCLES_G(0xAu);
}

static void v30i_f241(void)
{
	const uint32_t t1_value = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	V30_SORTIE8(v30.dw, t1_value);
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x8u);
}

static void v30i_f242(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	V30_SORTIE16(v30.dw, t1_value);
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	V30_CYCLES_G(0xAu);
}

static void v30i_f243(void)
{
	const uint32_t t1_condition = v30.ov;
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f244(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.ov == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f245(void)
{
	const uint32_t t1_condition = v30.cy;
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f246(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.cy == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f247(void)
{
	const uint32_t t1_condition = v30.z;
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f248(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.z == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f249(void)
{
	const uint32_t t1_condition = ((uint32_t)(v30.cy) | v30.z);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f250(void)
{
	const uint32_t t1_condition = (uint32_t)(((uint32_t)(v30.cy) | v30.z) == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f251(void)
{
	const uint32_t t1_condition = v30.s;
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f252(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.s == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f253(void)
{
	const uint32_t t1_condition = v30.p;
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f254(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.p == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f255(void)
{
	const uint32_t t1_condition = ((uint32_t)(((uint32_t)(v30.s) ^ v30.ov)) & (uint32_t)(v30.z == 0x0u));
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f256(void)
{
	const uint32_t t1_condition = ((uint32_t)(v30.z) | (uint32_t)(((uint32_t)(v30.s) ^ v30.ov) == 0x0u));
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f257(void)
{
	const uint32_t t1_condition = ((uint32_t)(v30.z) | ((uint32_t)(v30.s) ^ v30.ov));
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f258(void)
{
	const uint32_t t1_condition = ((uint32_t)((uint32_t)(((uint32_t)(v30.s) ^ v30.ov) == 0x0u)) & (uint32_t)(v30.z == 0x0u));
	const uint32_t t2_cycles = ((t1_condition) ? 0xAu : 0x4u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f259(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_difference));
}

static void v30i_f260(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_xor = (t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_xor));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_xor));
}

static void v30i_f261(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_difference));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_difference));
}

static void v30i_f262(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_and = (t1_left & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_and));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_and));
}

static void v30i_f263(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left - (((uint32_t)vi.o[0]) & 0xFFu))) - t2_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_difference));
}

static void v30i_f264(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_left + (((uint32_t)vi.o[0]) & 0xFFu))) + t2_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_sum));
}

static void v30i_f265(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_or = (t1_left | (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_or));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_or));
}

static void v30i_f266(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_sum = (uint32_t)(uint8_t)(t1_left + (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t1_left, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t1_left ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t2_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_sum));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_sum));
}

static void v30i_f267(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
}

static void v30i_f268(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_xor = (t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_xor));
}

static void v30i_f269(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_difference));
}

static void v30i_f270(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_and));
}

static void v30i_f271(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu))) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
}

static void v30i_f272(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[2]) & 0xFFu))) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
}

static void v30i_f273(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_or = (t2_rm | (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_or));
}

static void v30i_f274(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_sum));
}

static void v30i_f275(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
}

static void v30i_f276(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_xor = (t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_xor));
}

static void v30i_f277(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_difference));
}

static void v30i_f278(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_and));
}

static void v30i_f279(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[1]) & 0xFFu))) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
}

static void v30i_f280(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[1]) & 0xFFu))) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
}

static void v30i_f281(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_or = (t2_rm | (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_or));
}

static void v30i_f282(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[1]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_sum));
}

static void v30i_f283(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
}

static void v30i_f284(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
}

static void v30i_f285(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_xor = (t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_xor));
}

static void v30i_f286(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_xor = (t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_xor, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_xor));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_xor));
}

static void v30i_f287(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_difference));
}

static void v30i_f288(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_difference));
}

static void v30i_f289(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_and));
}

static void v30i_f290(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_and));
}

static void v30i_f291(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[0]) & 0xFFu))) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
}

static void v30i_f292(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_difference = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm - (((uint32_t)vi.o[2]) & 0xFFu))) - t3_carry);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_difference));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_difference));
}

static void v30i_f293(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[0]) & 0xFFu))) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
}

static void v30i_f294(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_sum = (uint32_t)(uint8_t)((uint32_t)((uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[2]) & 0xFFu))) + t3_carry);
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t3_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_sum));
}

static void v30i_f295(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_or = (t2_rm | (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_or));
}

static void v30i_f296(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_or = (t2_rm | (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_or, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_or == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_or));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_or));
}

static void v30i_f297(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[0]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_sum));
}

static void v30i_f298(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x12u);
	const uint32_t t3_sum = (uint32_t)(uint8_t)(t2_rm + (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(v30_carry_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_rm ^ (((uint32_t)vi.o[2]) & 0xFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_sum, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_sum));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_sum));
}

static void v30i_f299(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
}

static void v30i_f300(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_xor = (t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_xor)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_xor));
}

static void v30i_f301(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_difference));
}

static void v30i_f302(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_and = (t1_left & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_and)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_and));
}

static void v30i_f303(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) - t2_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_difference));
}

static void v30i_f304(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) + t2_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_sum));
}

static void v30i_f305(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_or = (t1_left | ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_or)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_or));
}

static void v30i_f306(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_sum = (uint32_t)(uint16_t)(t1_left + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t2_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_sum));
}

static void v30i_f307(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f308(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f309(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f310(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f311(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f312(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f313(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f314(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f315(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f316(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f317(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f318(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f319(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f320(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f321(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f322(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f323(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f324(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f325(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f326(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f327(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f328(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f329(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f330(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f331(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f332(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f333(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f334(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f335(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f336(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f337(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f338(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f339(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
}

static void v30i_f340(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_xor = (t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_xor)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_xor));
}

static void v30i_f341(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_difference = (uint32_t)(uint16_t)(t1_left - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t2_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_difference));
}

static void v30i_f342(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_and = (t1_left & ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_and)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_and));
}

static void v30i_f343(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) - t2_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_difference));
}

static void v30i_f344(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_carry = v30.cy;
	const uint32_t t3_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t1_left + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) + t2_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t2_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t2_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t3_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_sum));
}

static void v30i_f345(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_or = (t1_left | ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_or)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_or));
}

static void v30i_f346(void)
{
	V30_CYCLES_G(0x4u);
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_sum = (uint32_t)(uint16_t)(t1_left + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t1_left, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t1_left ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t2_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_sum)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_sum));
}

static void v30i_f347(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f348(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f349(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f350(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f351(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f352(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f353(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f354(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f355(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f356(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f357(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f358(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f359(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f360(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f361(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f362(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[1]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f363(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f364(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x11u : 0xDu);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
}

static void v30i_f365(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f366(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_xor = (t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_xor, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_xor == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_xor)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_xor));
}

static void v30i_f367(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f368(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_difference = (uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_difference));
}

static void v30i_f369(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f370(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_and = (t2_rm & ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_and));
}

static void v30i_f371(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f372(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_difference = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm - ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) - t4_carry);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_difference)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_difference));
}

static void v30i_f373(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f374(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_sum = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) + t4_carry);
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), t4_carry));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t5_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t5_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t5_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t5_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_sum));
}

static void v30i_f375(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f376(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_or = (t2_rm | ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_or, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_or == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_or)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_or));
}

static void v30i_f377(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f378(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t3_cycles);
	const uint32_t t4_sum = (uint32_t)(uint16_t)(t2_rm + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu));
	v30.cy = (uint8_t)(v30_carry_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ov = (uint8_t)(v30_overflow_add16(t2_rm, ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu), 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_rm ^ ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))) ^ t4_sum), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_sum, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_sum == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_sum)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_sum));
}

static void v30i_f379(void)
{
	const uint32_t t1_left = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_CYCLES_G(0x2u);
}

static void v30i_f380(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_CYCLES_G(0xAu);
}

static void v30i_f381(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_CYCLES_G(0xAu);
}

static void v30i_f382(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_CYCLES_G(0xAu);
}

static void v30i_f383(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t4_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t4_and));
	V30_CYCLES_G(0xAu);
}

static void v30i_f384(void)
{
	const uint32_t t1_left = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t3_and = (t1_left & t2_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	V30_CYCLES_G(0x2u);
}

static void v30i_f385(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f386(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f387(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f388(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_right = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t4_and = (t2_rm & t3_right);
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t4_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t4_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t4_and)));
	const uint32_t t5_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f389(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_rm = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t2_rm));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x3u);
}

static void v30i_f390(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE8((t2_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_rm));
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x12u);
}

static void v30i_f391(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE8((t2_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_rm));
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x12u);
}

static void v30i_f392(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE8((t2_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_rm));
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x12u);
}

static void v30i_f393(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE8((t2_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t3_rm));
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x12u);
}

static void v30i_f394(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_rm = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_rm));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t1_reg));
	V30_CYCLES_G(0x3u);
}

static void v30i_f395(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE16((t2_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_rm));
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t4_cycles = ((((t2_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f396(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE16((t2_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_rm));
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t4_cycles = ((((t2_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f397(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE16((t2_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_rm));
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t4_cycles = ((((t2_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f398(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t2_ea;
	const uint32_t t3_rm = V30_LIRE16((t2_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t3_rm));
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t4_cycles = ((((t2_ea) & 1u)) ? 0x18u : 0x10u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f399(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x2u);
}

static void v30i_f400(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x9u);
}

static void v30i_f401(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x9u);
}

static void v30i_f402(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x9u);
}

static void v30i_f403(void)
{
	const uint32_t t1_reg = v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t2_ea;
	V30_ECRIRE8((t2_ea & 0xFFFFFu), (uint8_t)(t1_reg));
	V30_CYCLES_G(0x9u);
}

static void v30i_f404(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t1_reg));
	V30_CYCLES_G(0x2u);
}

static void v30i_f405(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t3_cycles = ((((t2_ea) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f406(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t3_cycles = ((((t2_ea) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f407(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t3_cycles = ((((t2_ea) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f408(void)
{
	const uint32_t t1_reg = v30i_r16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_reg));
	const uint32_t t3_cycles = ((((t2_ea) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f409(void)
{
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))));
	V30_CYCLES_G(0x2u);
}

static void v30i_f410(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t2_rm));
	V30_CYCLES_G(0xBu);
}

static void v30i_f411(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t2_rm));
	V30_CYCLES_G(0xBu);
}

static void v30i_f412(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t2_rm));
	V30_CYCLES_G(0xBu);
}

static void v30i_f413(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30i_ecrire8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint8_t)(t2_rm));
	V30_CYCLES_G(0xBu);
}

static void v30i_f414(void)
{
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu))));
	V30_CYCLES_G(0x2u);
}

static void v30i_f415(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_rm));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f416(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_rm));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f417(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_rm));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f418(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_rm));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f419(void)
{
}

static void v30i_f420(void)
{
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(v30.ds0));
	V30_CYCLES_G(0x2u);
}

static void v30i_f421(void)
{
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(v30.ss));
	V30_CYCLES_G(0x2u);
}

static void v30i_f422(void)
{
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(v30.ps));
	V30_CYCLES_G(0x2u);
}

static void v30i_f423(void)
{
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(v30.ds1));
	V30_CYCLES_G(0x2u);
}

static void v30i_f424(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds0));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f425(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ss));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f426(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ps));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f427(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds1));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f428(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds0));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f429(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ss));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f430(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ps));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f431(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds1));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f432(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds0));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f433(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds0));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f434(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ss));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f435(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ss));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f436(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ps));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f437(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ps));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f438(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds1));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f439(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(v30.ds1));
	const uint32_t t2_cycles = ((((t1_ea) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f440(void)
{
	V30_CYCLES_G(0x4u);
}

static void v30i_f441(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f442(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f443(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f444(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f445(void)
{
	V30_CYCLES_G(0x2u);
}

static void v30i_f446(void)
{
	V30_CYCLES_G(0x2u);
	v30.ds0 = (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
}

static void v30i_f447(void)
{
	V30_CYCLES_G(0x2u);
	v30.ss = (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
}

static void v30i_f448(void)
{
	V30_CYCLES_G(0x2u);
	v30.ps = (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
}

static void v30i_f449(void)
{
	V30_CYCLES_G(0x2u);
	v30.ds1 = (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
}

static void v30i_f450(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	(void)t2_segment;
}

static void v30i_f451(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds0 = (uint16_t)(t2_segment);
}

static void v30i_f452(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ss = (uint16_t)(t2_segment);
}

static void v30i_f453(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ps = (uint16_t)(t2_segment);
}

static void v30i_f454(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds1 = (uint16_t)(t2_segment);
}

static void v30i_f455(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	(void)t2_segment;
}

static void v30i_f456(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds0 = (uint16_t)(t2_segment);
}

static void v30i_f457(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ss = (uint16_t)(t2_segment);
}

static void v30i_f458(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ps = (uint16_t)(t2_segment);
}

static void v30i_f459(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds1 = (uint16_t)(t2_segment);
}

static void v30i_f460(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	(void)t2_segment;
}

static void v30i_f461(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds0 = (uint16_t)(t2_segment);
}

static void v30i_f462(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ss = (uint16_t)(t2_segment);
}

static void v30i_f463(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ps = (uint16_t)(t2_segment);
}

static void v30i_f464(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds1 = (uint16_t)(t2_segment);
}

static void v30i_f465(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	(void)t2_segment;
}

static void v30i_f466(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds0 = (uint16_t)(t2_segment);
}

static void v30i_f467(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ss = (uint16_t)(t2_segment);
}

static void v30i_f468(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ps = (uint16_t)(t2_segment);
}

static void v30i_f469(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_segment = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_cycles = ((((t1_ea) & 1u)) ? 0xFu : 0xBu);
	V30_CYCLES_G(t3_cycles);
	v30.ds1 = (uint16_t)(t2_segment);
}

static void v30i_f470(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x15u);
}

static void v30i_f471(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x15u);
}

static void v30i_f472(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x15u);
}

static void v30i_f473(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x15u);
}

static void v30i_f474(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t2_ea;
	V30_ECRIRE16((t2_ea & 0xFFFFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x15u);
}

static void v30i_f475(void)
{
	V30_CYCLES_G(0x3u);
}

static void v30i_f476(void)
{
	const uint32_t t1_reg = v30.cw;
	v30.cw = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f477(void)
{
	const uint32_t t1_reg = v30.dw;
	v30.dw = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f478(void)
{
	const uint32_t t1_reg = v30.bw;
	v30.bw = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f479(void)
{
	const uint32_t t1_reg = v30.sp;
	v30.sp = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f480(void)
{
	const uint32_t t1_reg = v30.bp;
	v30.bp = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f481(void)
{
	const uint32_t t1_reg = v30.ix;
	v30.ix = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f482(void)
{
	const uint32_t t1_reg = v30.iy;
	v30.iy = (uint16_t)(v30.aw);
	v30.aw = (uint16_t)(t1_reg);
	V30_CYCLES_G(0x3u);
}

static void v30i_f483(void)
{
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((((((uint32_t)(uint8_t)(v30_shr32((uint32_t)(uint8_t)(v30.aw), 0x7u))) & 1u)) ? 0xFFu : 0x0u), 0x8u))));
	V30_CYCLES_G(0x2u);
}

static void v30i_f484(void)
{
	v30.dw = (uint16_t)((((((uint32_t)(uint8_t)(v30_shr32((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(v30.aw, 0x8u))), 0x7u))) & 1u)) ? 0xFFFFu : 0x0u));
	V30_CYCLES_G(0x4u);
}

static void v30i_f485(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(v30.ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ps = (uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	const uint32_t t1_cycles = ((((v30.sp) & 1u)) ? 0x1Du : 0x15u);
	V30_CYCLES_G(t1_cycles);
	vi.cible = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
}

static void v30i_f486(void)
{
	V30_CYCLES_G(0x5u);
}

static void v30i_f487(void)
{
	const uint32_t t1_psw = ((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)((0x7002u | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0x0u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.p, 0x2u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ac, 0x4u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.z, 0x6u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.s, 0x7u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.brk, 0x8u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ie, 0x9u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.dir, 0xAu)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ov, 0xBu)))) | (uint32_t)(uint16_t)(v30_shl32(v30.md, 0xFu)));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t1_psw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f488(void)
{
	const uint32_t t1_psw = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.cy = (uint8_t)(((t1_psw) & 1u));
	v30.p = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x2u))) & 1u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x4u))) & 1u));
	v30.z = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x6u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x7u))) & 1u));
	v30.brk = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x8u))) & 1u));
	v30.ie = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0x9u))) & 1u));
	v30.dir = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0xAu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_psw, 0xBu))) & 1u));
	v30.md = (uint8_t)(0x1u);
	V30_CYCLES_G(0x8u);
	vi.pas_a_pas = 1;
}

static void v30i_f489(void)
{
	const uint32_t t1_ah = (uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(v30.aw, 0x8u)));
	v30.cy = (uint8_t)(((t1_ah) & 1u));
	v30.p = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_ah, 0x2u))) & 1u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_ah, 0x4u))) & 1u));
	v30.z = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_ah, 0x6u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_ah, 0x7u))) & 1u));
	v30.md = (uint8_t)(0x1u);
	V30_CYCLES_G(0x3u);
}

static void v30i_f490(void)
{
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((uint32_t)(uint8_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)(((uint32_t)((0x7002u | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0x0u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.p, 0x2u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ac, 0x4u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.z, 0x6u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.s, 0x7u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.brk, 0x8u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ie, 0x9u)))) | (uint32_t)(uint16_t)(v30_shl32(v30.dir, 0xAu)))) | (uint32_t)(uint16_t)(v30_shl32(v30.ov, 0xBu)))) | (uint32_t)(uint16_t)(v30_shl32(v30.md, 0xFu)))), 0x8u))));
	V30_CYCLES_G(0x3u);
}

static void v30i_f491(void)
{
	const uint32_t t1_value = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) & 0xFFFFFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t1_value));
	V30_CYCLES_G(0xAu);
}

static void v30i_f492(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) & 0xFFFFFu));
	v30.aw = (uint16_t)(t1_value);
	const uint32_t t2_cycles = ((((((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)) & 1u)) ? 0xEu : 0xAu);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f493(void)
{
	V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
	V30_CYCLES_G(0x9u);
}

static void v30i_f494(void)
{
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu))) & 0xFFFFFu), (uint16_t)(v30.aw));
	const uint32_t t1_cycles = ((((((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f495(void)
{
	const uint32_t t1_value = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)(t1_value));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x8u);
}

static void v30i_f496(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(t1_value));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f497(void)
{
	const uint32_t t1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
	const uint32_t t2_destination = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_destination - t1_source);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_destination, t1_source, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_destination, t1_source, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_destination ^ t1_source)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0xEu);
}

static void v30i_f498(void)
{
	const uint32_t t1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
	const uint32_t t2_destination = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t2_destination - t1_source);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_destination, t1_source, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_destination, t1_source, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_destination ^ t1_source)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	V30_CYCLES_G(0xEu);
}

static void v30i_f499(void)
{
	const uint32_t t1_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t2_and = (t1_left & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_and));
	V30_CYCLES_G(0x4u);
}

static void v30i_f500(void)
{
	const uint32_t t1_left = v30.aw;
	const uint32_t t2_and = (t1_left & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.ac = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_and)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f501(void)
{
	V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f502(void)
{
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(v30.aw));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	const uint32_t t1_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f503(void)
{
	const uint32_t t1_value = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t1_value));
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f504(void)
{
	const uint32_t t1_value = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + v30.ix)) & 0xFFFFFu));
	v30.aw = (uint16_t)(t1_value);
	v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	const uint32_t t2_cycles = ((((v30.ix) & 1u)) ? 0x8u : 0x4u);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f505(void)
{
	const uint32_t t1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
	const uint32_t t2_left = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t3_difference = (uint32_t)(uint8_t)(t2_left - t1_source);
	v30.cy = (uint8_t)(v30_carry_sub8(t2_left, t1_source, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub8(t2_left, t1_source, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_left ^ t1_source)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_difference, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_difference));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f506(void)
{
	const uint32_t t1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
	const uint32_t t2_left = v30.aw;
	const uint32_t t3_difference = (uint32_t)(uint16_t)(t2_left - t1_source);
	v30.cy = (uint8_t)(v30_carry_sub16(t2_left, t1_source, 0x0u));
	v30.ov = (uint8_t)(v30_overflow_sub16(t2_left, t1_source, 0x0u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_left ^ t1_source)) ^ t3_difference), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_difference, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_difference == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_difference)));
	v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
	const uint32_t t4_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f507(void)
{
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | (((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f508(void)
{
	v30.cw = (uint16_t)(((uint32_t)(((uint32_t)(v30.cw) & 0xFF00u)) | (((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f509(void)
{
	v30.dw = (uint16_t)(((uint32_t)(((uint32_t)(v30.dw) & 0xFF00u)) | (((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f510(void)
{
	v30.bw = (uint16_t)(((uint32_t)(((uint32_t)(v30.bw) & 0xFF00u)) | (((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f511(void)
{
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((((uint32_t)vi.o[0]) & 0xFFu), 0x8u))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f512(void)
{
	v30.cw = (uint16_t)(((uint32_t)(((uint32_t)(v30.cw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((((uint32_t)vi.o[0]) & 0xFFu), 0x8u))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f513(void)
{
	v30.dw = (uint16_t)(((uint32_t)(((uint32_t)(v30.dw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((((uint32_t)vi.o[0]) & 0xFFu), 0x8u))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f514(void)
{
	v30.bw = (uint16_t)(((uint32_t)(((uint32_t)(v30.bw) & 0xFFu)) | (uint32_t)(uint16_t)(v30_shl32((((uint32_t)vi.o[0]) & 0xFFu), 0x8u))));
	V30_CYCLES_G(0x4u);
}

static void v30i_f515(void)
{
	v30.aw = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f516(void)
{
	v30.cw = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f517(void)
{
	v30.dw = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f518(void)
{
	v30.bw = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f519(void)
{
	v30.sp = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f520(void)
{
	v30.bp = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f521(void)
{
	v30.ix = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f522(void)
{
	v30.iy = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x4u);
}

static void v30i_f523(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t1_value))), (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t4_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t3_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t2_shifted) ? ((t3_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t4_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite(t4_shra) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_shra : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f524(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	(void)t1_value;
}

static void v30i_f525(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_shr32(t1_value, (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t4_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t3_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t2_shifted) ? ((t3_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t4_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite(t4_shr) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_shr : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f526(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_shl32(t1_value, (((uint32_t)vi.o[0]) & 0xFFu)));
	const uint32_t t4_shl = (uint32_t)(uint8_t)(t3_shifted);
	v30.cy = (uint8_t)(((t2_shifted) ? (((uint32_t)(v30_shr32(t3_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t4_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite(t4_shl) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_shl : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f527(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rorc = v30_h_rorc8(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_rorc : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f528(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rolc = v30_h_rolc8(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_rolc : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f529(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_ror = v30_h_ror8(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_ror : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f530(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rol = v30_h_rol8(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t2_shifted) ? t4_rol : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f531(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shra) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shra));
}

static void v30i_f532(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f533(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shr) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shr));
}

static void v30i_f534(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint8_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shl) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shl));
}

static void v30i_f535(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rorc));
}

static void v30i_f536(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rolc));
}

static void v30i_f537(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_ror));
}

static void v30i_f538(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rol));
}

static void v30i_f539(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[1]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shra) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shra));
}

static void v30i_f540(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f541(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[1]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shr) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shr));
}

static void v30i_f542(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint8_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shl) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shl));
}

static void v30i_f543(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rorc));
}

static void v30i_f544(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rolc));
}

static void v30i_f545(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_ror));
}

static void v30i_f546(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol8(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rol));
}

static void v30i_f547(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shra) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shra));
}

static void v30i_f548(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f549(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shr) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shr));
}

static void v30i_f550(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint8_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shl) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shl));
}

static void v30i_f551(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rorc));
}

static void v30i_f552(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rolc));
}

static void v30i_f553(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_ror));
}

static void v30i_f554(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol8(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rol));
}

static void v30i_f555(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shra) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shra));
}

static void v30i_f556(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f557(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shr) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shr));
}

static void v30i_f558(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint8_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shl) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_shl));
}

static void v30i_f559(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rorc));
}

static void v30i_f560(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rolc));
}

static void v30i_f561(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_ror));
}

static void v30i_f562(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol8(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t5_rol));
}

static void v30i_f563(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t1_value))), (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t4_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t3_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t2_shifted) ? ((t3_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t4_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite((uint32_t)(uint8_t)(t4_shra)) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_shra : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f564(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	(void)t1_value;
}

static void v30i_f565(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_shr32(t1_value, (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t4_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t2_shifted) ? ((t3_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t4_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite((uint32_t)(uint8_t)(t4_shr)) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_shr : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f566(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_shifted = (uint32_t)(v30_shl32(t1_value, (((uint32_t)vi.o[0]) & 0xFFu)));
	const uint32_t t4_shl = (uint32_t)(uint16_t)(t3_shifted);
	v30.cy = (uint8_t)(((t2_shifted) ? (((uint32_t)(v30_shr32(t3_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t2_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t4_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t2_shifted) ? (uint32_t)(t4_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t2_shifted) ? v30_parite((uint32_t)(uint8_t)(t4_shl)) : v30.p));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_shl : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f567(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rorc = v30_h_rorc16(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_rorc : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f568(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rolc = v30_h_rolc16(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_rolc : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f569(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_ror = v30_h_ror16(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_ror : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f570(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x7u);
	const uint32_t t2_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t3_carry = v30.cy;
	const uint32_t t4_rol = v30_h_rol16(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t1_value, (((uint32_t)vi.o[0]) & 0xFFu), t3_carry));
	const uint32_t t5_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t5_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t2_shifted) ? t4_rol : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f571(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shra)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shra));
}

static void v30i_f572(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f573(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shr)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shr));
}

static void v30i_f574(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint16_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shl)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shl));
}

static void v30i_f575(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rorc));
}

static void v30i_f576(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rolc));
}

static void v30i_f577(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_ror));
}

static void v30i_f578(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rol));
}

static void v30i_f579(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[1]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shra)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shra));
}

static void v30i_f580(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f581(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[1]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shr)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shr));
}

static void v30i_f582(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint16_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shl)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shl));
}

static void v30i_f583(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc16(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rorc));
}

static void v30i_f584(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc16(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rolc));
}

static void v30i_f585(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror16(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_ror));
}

static void v30i_f586(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[1]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol16(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, (((uint32_t)vi.o[1]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[1]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rol));
}

static void v30i_f587(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shra)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shra));
}

static void v30i_f588(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f589(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[0]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shr)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shr));
}

static void v30i_f590(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint16_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shl)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shl));
}

static void v30i_f591(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc16(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rorc));
}

static void v30i_f592(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc16(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rolc));
}

static void v30i_f593(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror16(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_ror));
}

static void v30i_f594(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[0]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol16(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, (((uint32_t)vi.o[0]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[0]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rol));
}

static void v30i_f595(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shra)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shra));
}

static void v30i_f596(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
}

static void v30i_f597(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)((((uint32_t)vi.o[2]) & 0xFFu) - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shr)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shr));
}

static void v30i_f598(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu)));
	const uint32_t t5_shl = (uint32_t)(uint16_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shl)) : v30.p));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_shl));
}

static void v30i_f599(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rorc));
}

static void v30i_f600(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rolc));
}

static void v30i_f601(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_ror));
}

static void v30i_f602(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x13u);
	const uint32_t t3_shifted = (uint32_t)((((uint32_t)vi.o[2]) & 0xFFu) != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol16(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, (((uint32_t)vi.o[2]) & 0xFFu), t4_carry));
	const uint32_t t6_cycles = (((uint32_t)vi.o[2]) & 0xFFu);
	V30_CYCLES_G(t6_cycles);
	if (t3_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t5_rol));
}

static void v30i_f603(void)
{
	const uint32_t t1_return = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + (((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u)) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x18u);
	vi.cible = (uint16_t)(t1_return);
}

static void v30i_f604(void)
{
	const uint32_t t1_return = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	V30_CYCLES_G(0x13u);
	vi.cible = (uint16_t)(t1_return);
}

static void v30i_f605(void)
{
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu))));
	const uint32_t t1_next = V30_LIRE16(((uint32_t)(((uint32_t)(v30.ea) & 0xF0000u)) | ((uint32_t)((uint32_t)((uint32_t)(v30.ea) + 0x2u)) & 0xFFFFu)));
	v30.ds1 = (uint16_t)(t1_next);
	const uint32_t t2_cycles = ((((v30.ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f606(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds1 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f607(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds1 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f608(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds1 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f609(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds1 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f610(void)
{
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu))));
	const uint32_t t1_next = V30_LIRE16(((uint32_t)(((uint32_t)(v30.ea) & 0xF0000u)) | ((uint32_t)((uint32_t)((uint32_t)(v30.ea) + 0x2u)) & 0xFFFFu)));
	v30.ds0 = (uint16_t)(t1_next);
	const uint32_t t2_cycles = ((((v30.ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f611(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds0 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f612(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds0 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f613(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds0 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f614(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30i_ecrire16((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu), (uint16_t)(t2_offset));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ds0 = (uint16_t)(t3_next);
	const uint32_t t4_cycles = ((((t1_ea) & 1u)) ? 0x1Au : 0x12u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f615(void)
{
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)((((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f616(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((((uint32_t)vi.o[2]) & 0xFFu)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f617(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((((uint32_t)vi.o[1]) & 0xFFu)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f618(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((((uint32_t)vi.o[0]) & 0xFFu)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f619(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((((uint32_t)vi.o[2]) & 0xFFu)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f620(void)
{
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f621(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0xFu);
}

static void v30i_f622(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0xFu);
}

static void v30i_f623(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0xFu);
}

static void v30i_f624(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu)));
	V30_CYCLES_G(0xFu);
}

static void v30i_f625(void)
{
	v30.sp = (uint16_t)(v30.bp);
	const uint32_t t1_bp = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.bp = (uint16_t)(t1_bp);
	V30_CYCLES_G(0x8u);
}

static void v30i_f626(void)
{
	const uint32_t t1_return = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ps = (uint16_t)(t2_segment);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + (((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u)) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x20u);
	vi.cible = (uint16_t)(t1_return);
}

static void v30i_f627(void)
{
	const uint32_t t1_return = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ps = (uint16_t)(t2_segment);
	V30_CYCLES_G(0x1Du);
	vi.cible = (uint16_t)(t1_return);
}

static void v30i_f628(void)
{
	if (0x1u) v30i_interruption((uint8_t)(0x3u), (uint16_t)((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x32u);
}

static void v30i_f629(void)
{
	if (0x1u) v30i_interruption((uint8_t)((((uint32_t)vi.o[0]) & 0xFFu)), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x32u);
}

static void v30i_f630(void)
{
	const uint32_t t1_ov = v30.ov;
	if (t1_ov) v30i_interruption((uint8_t)(0x4u), (uint16_t)((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t2_cycles = ((t1_ov) ? 0x34u : 0x3u);
	V30_CYCLES_G(t2_cycles);
}

static void v30i_f631(void)
{
	const uint32_t t1_return = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	const uint32_t t2_segment = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.ps = (uint16_t)(t2_segment);
	const uint32_t t3_psw = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0x2u));
	v30.cy = (uint8_t)(((t3_psw) & 1u));
	v30.p = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x2u))) & 1u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x4u))) & 1u));
	v30.z = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x6u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x7u))) & 1u));
	v30.brk = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x8u))) & 1u));
	v30.ie = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0x9u))) & 1u));
	v30.dir = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0xAu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_psw, 0xBu))) & 1u));
	v30.md = (uint8_t)(0x1u);
	V30_CYCLES_G(0x8u);
	vi.pas_a_pas = 1;
	V30_CYCLES_G(0x27u);
	vi.cible = (uint16_t)(t1_return);
}

static void v30i_f632(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shra = (uint32_t)(uint8_t)(v30_sar32((int8_t)(uint8_t)(t1_value), 0x1u));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_shra, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_shra));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_shra));
}

static void v30i_f633(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	(void)t1_value;
}

static void v30i_f634(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shr = (uint32_t)(uint8_t)(v30_shr32(t1_value, 0x1u));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_shr, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_shr));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_shr), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_shr));
}

static void v30i_f635(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shl = (uint32_t)(uint8_t)(v30_shl32(t1_value, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_value, 0x7u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_shl, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_shl));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_shl), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_shl));
}

static void v30i_f636(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rorc = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t1_value, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(v30.cy, 0x7u)));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_rorc), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_rorc));
}

static void v30i_f637(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rolc = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t1_value, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_value, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_rolc), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_rolc));
}

static void v30i_f638(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_ror = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t1_value, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(t1_value, 0x7u)));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_ror), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_ror));
}

static void v30i_f639(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rol = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t1_value, 0x1u))) | (uint32_t)(uint8_t)(v30_shr32(t1_value, 0x7u)));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t1_value, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t1_value ^ t2_rol), 0x7u))) & 1u));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_rol));
}

static void v30i_f640(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint8_t)(v30_sar32((int8_t)(uint8_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shra, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shra));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shra));
}

static void v30i_f641(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f642(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shr, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shr));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shr), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shr));
}

static void v30i_f643(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shl, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shl));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shl), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shl));
}

static void v30i_f644(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(v30.cy, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rorc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rorc));
}

static void v30i_f645(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rolc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rolc));
}

static void v30i_f646(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_ror), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_ror));
}

static void v30i_f647(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rol), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rol));
}

static void v30i_f648(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint8_t)(v30_sar32((int8_t)(uint8_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shra, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shra));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shra));
}

static void v30i_f649(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f650(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shr, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shr));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shr), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shr));
}

static void v30i_f651(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shl, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shl));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shl), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shl));
}

static void v30i_f652(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(v30.cy, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rorc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rorc));
}

static void v30i_f653(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rolc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rolc));
}

static void v30i_f654(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_ror), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_ror));
}

static void v30i_f655(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rol), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rol));
}

static void v30i_f656(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint8_t)(v30_sar32((int8_t)(uint8_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shra, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shra));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shra));
}

static void v30i_f657(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f658(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shr, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shr));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shr), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shr));
}

static void v30i_f659(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shl, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shl));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shl), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shl));
}

static void v30i_f660(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(v30.cy, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rorc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rorc));
}

static void v30i_f661(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rolc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rolc));
}

static void v30i_f662(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_ror), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_ror));
}

static void v30i_f663(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rol), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rol));
}

static void v30i_f664(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint8_t)(v30_sar32((int8_t)(uint8_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shra, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shra));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shra));
}

static void v30i_f665(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f666(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shr, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shr));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shr), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shr));
}

static void v30i_f667(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_shl, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_shl));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_shl), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_shl));
}

static void v30i_f668(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(v30.cy, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rorc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rorc));
}

static void v30i_f669(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rolc), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rolc));
}

static void v30i_f670(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_ror), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_ror));
}

static void v30i_f671(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint8_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u)));
	v30.cy = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x7u))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((t2_rm ^ t3_rol), 0x7u))) & 1u));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_rol));
}

static void v30i_f672(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shra = (uint32_t)(uint16_t)(v30_sar32((int16_t)(uint16_t)(t1_value), 0x1u));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_shra, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_shra)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_shra));
}

static void v30i_f673(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	(void)t1_value;
}

static void v30i_f674(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shr = (uint32_t)(uint16_t)(v30_shr32(t1_value, 0x1u));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_shr, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_shr)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_shr), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_shr));
}

static void v30i_f675(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_shl = (uint32_t)(uint16_t)(v30_shl32(t1_value, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_value, 0xFu))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_shl, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_shl)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_shl), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_shl));
}

static void v30i_f676(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rorc = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t1_value, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0xFu)));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_rorc), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_rorc));
}

static void v30i_f677(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rolc = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t1_value, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_value, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_rolc), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_rolc));
}

static void v30i_f678(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_ror = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t1_value, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(t1_value, 0xFu)));
	v30.cy = (uint8_t)(((t1_value) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_ror), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_ror));
}

static void v30i_f679(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_rol = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t1_value, 0x1u))) | (uint32_t)(uint16_t)(v30_shr32(t1_value, 0xFu)));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_value, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t1_value ^ t2_rol), 0xFu))) & 1u));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_rol));
}

static void v30i_f680(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint16_t)(v30_sar32((int16_t)(uint16_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shra, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shra)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shra));
}

static void v30i_f681(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f682(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shr, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shr)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shr), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shr));
}

static void v30i_f683(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shl, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shl)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shl), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shl));
}

static void v30i_f684(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rorc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rorc));
}

static void v30i_f685(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rolc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rolc));
}

static void v30i_f686(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_ror), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_ror));
}

static void v30i_f687(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rol), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rol));
}

static void v30i_f688(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint16_t)(v30_sar32((int16_t)(uint16_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shra, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shra)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shra));
}

static void v30i_f689(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f690(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shr, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shr)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shr), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shr));
}

static void v30i_f691(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shl, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shl)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shl), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shl));
}

static void v30i_f692(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rorc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rorc));
}

static void v30i_f693(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rolc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rolc));
}

static void v30i_f694(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_ror), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_ror));
}

static void v30i_f695(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rol), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rol));
}

static void v30i_f696(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint16_t)(v30_sar32((int16_t)(uint16_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shra, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shra)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shra));
}

static void v30i_f697(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f698(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shr, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shr)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shr), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shr));
}

static void v30i_f699(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shl, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shl)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shl), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shl));
}

static void v30i_f700(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rorc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rorc));
}

static void v30i_f701(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rolc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rolc));
}

static void v30i_f702(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_ror), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_ror));
}

static void v30i_f703(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rol), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rol));
}

static void v30i_f704(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shra = (uint32_t)(uint16_t)(v30_sar32((int16_t)(uint16_t)(t2_rm), 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shra, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shra == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shra)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)(0x0u);
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shra));
}

static void v30i_f705(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	(void)t2_rm;
}

static void v30i_f706(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shr = (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shr, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shr == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shr)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shr), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shr));
}

static void v30i_f707(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_shl = (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_shl, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_shl == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_shl)));
	V30_CYCLES_G(0x1u);
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_shl), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_shl));
}

static void v30i_f708(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rorc = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(v30.cy, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rorc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rorc));
}

static void v30i_f709(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rolc = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | v30.cy);
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rolc), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rolc));
}

static void v30i_f710(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_ror = ((uint32_t)((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shl32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)(((t2_rm) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_ror), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_ror));
}

static void v30i_f711(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x10u);
	const uint32_t t3_rol = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x1u))) | (uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu)));
	v30.cy = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_rm, 0xFu))) & 1u));
	v30.ov = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32((t2_rm ^ t3_rol), 0xFu))) & 1u));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_rol));
}

static void v30i_f712(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t1_value))), (uint32_t)(uint8_t)(t2_count - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shra) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_shra : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f713(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	(void)t1_value;
	(void)t2_count;
}

static void v30i_f714(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t1_value, (uint32_t)(uint8_t)(t2_count - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shr) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_shr : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f715(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t1_value, t2_count));
	const uint32_t t5_shl = (uint32_t)(uint8_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t5_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite(t5_shl) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_shl : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f716(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc8(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_rorc : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f717(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc8(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_rolc : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f718(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror8(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_ror : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f719(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol8(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((t3_shifted) ? t5_rol : v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f720(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shra) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shra));
}

static void v30i_f721(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f722(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shr) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shr));
}

static void v30i_f723(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint8_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shl) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shl));
}

static void v30i_f724(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rorc));
}

static void v30i_f725(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rolc));
}

static void v30i_f726(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_ror));
}

static void v30i_f727(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rol));
}

static void v30i_f728(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shra) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shra));
}

static void v30i_f729(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f730(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shr) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shr));
}

static void v30i_f731(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint8_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shl) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shl));
}

static void v30i_f732(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rorc));
}

static void v30i_f733(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rolc));
}

static void v30i_f734(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_ror));
}

static void v30i_f735(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rol));
}

static void v30i_f736(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shra) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shra));
}

static void v30i_f737(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f738(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shr) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shr));
}

static void v30i_f739(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint8_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shl) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shl));
}

static void v30i_f740(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rorc));
}

static void v30i_f741(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rolc));
}

static void v30i_f742(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_ror));
}

static void v30i_f743(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rol));
}

static void v30i_f744(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint8_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shra, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shra) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shra));
}

static void v30i_f745(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f746(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint8_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shr, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shr) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shr));
}

static void v30i_f747(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint8_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x8u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint8_t)(v30_shr32(t6_shl, 0x7u))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite(t6_shl) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_shl));
}

static void v30i_f748(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rorc));
}

static void v30i_f749(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rolc));
}

static void v30i_f750(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_ror));
}

static void v30i_f751(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol8(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol8_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t6_rol));
}

static void v30i_f752(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t1_value))), (uint32_t)(uint8_t)(t2_count - 0x1u)));
	const uint32_t t5_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t4_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shra)) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_shra : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f753(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	(void)t1_value;
	(void)t2_count;
}

static void v30i_f754(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shr32(t1_value, (uint32_t)(uint8_t)(t2_count - 0x1u)));
	const uint32_t t5_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t4_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t3_shifted) ? ((t4_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shr)) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_shr : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f755(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_shifted = (uint32_t)(v30_shl32(t1_value, t2_count));
	const uint32_t t5_shl = (uint32_t)(uint16_t)(t4_shifted);
	v30.cy = (uint8_t)(((t3_shifted) ? (((uint32_t)(v30_shr32(t4_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t3_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t5_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t3_shifted) ? (uint32_t)(t5_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t3_shifted) ? v30_parite((uint32_t)(uint8_t)(t5_shl)) : v30.p));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_shl : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f756(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rorc = v30_h_rorc16(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_rorc : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f757(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rolc = v30_h_rolc16(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_rolc : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f758(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_ror = v30_h_ror16(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_ror : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f759(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x7u);
	const uint32_t t3_shifted = (uint32_t)(t2_count != 0x0u);
	const uint32_t t4_carry = v30.cy;
	const uint32_t t5_rol = v30_h_rol16(t1_value, t2_count, t4_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t1_value, t2_count, t4_carry));
	const uint32_t t6_cycles = t2_count;
	V30_CYCLES_G(t6_cycles);
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(((t3_shifted) ? t5_rol : v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu)))));
}

static void v30i_f760(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shra)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shra));
}

static void v30i_f761(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f762(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shr)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shr));
}

static void v30i_f763(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint16_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shl)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shl));
}

static void v30i_f764(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rorc));
}

static void v30i_f765(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rolc));
}

static void v30i_f766(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_ror));
}

static void v30i_f767(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rol));
}

static void v30i_f768(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shra)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shra));
}

static void v30i_f769(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f770(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shr)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shr));
}

static void v30i_f771(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint16_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shl)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shl));
}

static void v30i_f772(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rorc));
}

static void v30i_f773(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rolc));
}

static void v30i_f774(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_ror));
}

static void v30i_f775(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rol));
}

static void v30i_f776(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shra)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shra));
}

static void v30i_f777(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f778(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shr)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shr));
}

static void v30i_f779(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint16_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shl)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shl));
}

static void v30i_f780(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rorc));
}

static void v30i_f781(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rolc));
}

static void v30i_f782(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_ror));
}

static void v30i_f783(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rol));
}

static void v30i_f784(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm))), (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shra = (uint32_t)(uint16_t)((uint32_t)(v30_sar32((int32_t)(uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)((uint32_t)(uint16_t)(t5_shifted)))), 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shra, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shra == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shra)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shra));
}

static void v30i_f785(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	(void)t2_rm;
	(void)t3_count;
}

static void v30i_f786(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shr32(t2_rm, (uint32_t)(uint8_t)(t3_count - 0x1u)));
	const uint32_t t6_shr = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_shifted, 0x1u)));
	v30.cy = (uint8_t)(((t4_shifted) ? ((t5_shifted) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shr, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shr == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shr)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shr));
}

static void v30i_f787(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_shifted = (uint32_t)(v30_shl32(t2_rm, t3_count));
	const uint32_t t6_shl = (uint32_t)(uint16_t)(t5_shifted);
	v30.cy = (uint8_t)(((t4_shifted) ? (((uint32_t)(v30_shr32(t5_shifted, 0x10u))) & 1u) : v30.cy));
	v30.s = (uint8_t)(((t4_shifted) ? (((uint32_t)(uint16_t)(v30_shr32(t6_shl, 0xFu))) & 1u) : v30.s));
	v30.z = (uint8_t)(((t4_shifted) ? (uint32_t)(t6_shl == 0x0u) : v30.z));
	v30.p = (uint8_t)(((t4_shifted) ? v30_parite((uint32_t)(uint8_t)(t6_shl)) : v30.p));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_shl));
}

static void v30i_f788(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rorc = v30_h_rorc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rorc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rorc));
}

static void v30i_f789(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rolc = v30_h_rolc16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rolc16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rolc));
}

static void v30i_f790(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_ror = v30_h_ror16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_ror16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_ror));
}

static void v30i_f791(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_count = (uint32_t)(uint8_t)(v30.cw);
	V30_CYCLES_G(0x13u);
	const uint32_t t4_shifted = (uint32_t)(t3_count != 0x0u);
	const uint32_t t5_carry = v30.cy;
	const uint32_t t6_rol = v30_h_rol16(t2_rm, t3_count, t5_carry);
	v30.cy = (uint8_t)(v30_h_rol16_cy(t2_rm, t3_count, t5_carry));
	const uint32_t t7_cycles = t3_count;
	V30_CYCLES_G(t7_cycles);
	if (t4_shifted) V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t6_rol));
}

static void v30i_f792(void)
{
	const uint32_t t1_cvtbd = v30_h_cvtbd(v30.aw);
	v30.aw = (uint16_t)(t1_cvtbd);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t1_cvtbd, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t1_cvtbd == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t1_cvtbd)));
	V30_CYCLES_G(0xFu);
}

static void v30i_f793(void)
{
	const uint32_t t1_cvtdb = v30_h_cvtdb(v30.aw);
	v30.aw = (uint16_t)(t1_cvtdb);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32((uint32_t)(uint8_t)(t1_cvtdb), 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)((uint32_t)(uint8_t)(t1_cvtdb) == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t1_cvtdb)));
	V30_CYCLES_G(0x7u);
}

static void v30i_f794(void)
{
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((v30.cy) ? 0xFFu : 0x0u)));
	V30_CYCLES_G(0x3u);
}

static void v30i_f795(void)
{
	const uint32_t t1_value = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + (uint32_t)(uint16_t)((uint32_t)(v30.bw) + (uint32_t)(uint8_t)(v30.aw)))) & 0xFFFFFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | t1_value));
	V30_CYCLES_G(0x9u);
}

static void v30i_f796(void)
{
	V30_CYCLES_G(0x2u);
}

static void v30i_f797(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_ignored = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x2u);
	(void)t2_ignored;
}

static void v30i_f798(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_ignored = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x2u);
	(void)t2_ignored;
}

static void v30i_f799(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_ignored = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x2u);
	(void)t2_ignored;
}

static void v30i_f800(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_ignored = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x2u);
	(void)t2_ignored;
}

static void v30i_f801(void)
{
	const uint32_t t1_counter = (uint32_t)(uint16_t)((uint32_t)(v30.cw) - 0x1u);
	v30.cw = (uint16_t)(t1_counter);
	const uint32_t t2_condition = ((uint32_t)((uint32_t)(v30.z == 0x0u)) & (uint32_t)(t1_counter != 0x0u));
	const uint32_t t3_cycles = ((t2_condition) ? 0xEu : 0x5u);
	V30_CYCLES_G(t3_cycles);
	vi.cible = (uint16_t)((t2_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f802(void)
{
	const uint32_t t1_counter = (uint32_t)(uint16_t)((uint32_t)(v30.cw) - 0x1u);
	v30.cw = (uint16_t)(t1_counter);
	const uint32_t t2_condition = ((uint32_t)(v30.z) & (uint32_t)(t1_counter != 0x0u));
	const uint32_t t3_cycles = ((t2_condition) ? 0xEu : 0x5u);
	V30_CYCLES_G(t3_cycles);
	vi.cible = (uint16_t)((t2_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f803(void)
{
	const uint32_t t1_counter = (uint32_t)(uint16_t)((uint32_t)(v30.cw) - 0x1u);
	v30.cw = (uint16_t)(t1_counter);
	const uint32_t t2_condition = (uint32_t)(t1_counter != 0x0u);
	const uint32_t t3_cycles = ((t2_condition) ? 0xDu : 0x5u);
	V30_CYCLES_G(t3_cycles);
	vi.cible = (uint16_t)((t2_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f804(void)
{
	const uint32_t t1_condition = (uint32_t)(v30.cw == 0x0u);
	const uint32_t t2_cycles = ((t1_condition) ? 0xDu : 0x5u);
	V30_CYCLES_G(t2_cycles);
	vi.cible = (uint16_t)((t1_condition) ? (((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu) : (((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f805(void)
{
	v30.aw = (uint16_t)((v30.aw & 0xFF00u) | V30_ENTREE8((((uint32_t)vi.o[0]) & 0xFFFFu)));
	V30_CYCLES_G(0x9u);
}

static void v30i_f806(void)
{
	v30.aw = V30_ENTREE16((((uint32_t)vi.o[0]) & 0xFFFFu));
	const uint32_t t1_cycles = (((((((uint32_t)vi.o[0]) & 0xFFFFu)) & 1u)) ? 0xDu : 0x9u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f807(void)
{
	V30_SORTIE8((((uint32_t)vi.o[0]) & 0xFFFFu), (uint32_t)(uint8_t)(v30.aw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f808(void)
{
	V30_SORTIE16((((uint32_t)vi.o[0]) & 0xFFFFu), v30.aw);
	const uint32_t t1_cycles = (((((((uint32_t)vi.o[0]) & 0xFFFFu)) & 1u)) ? 0xCu : 0x8u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f809(void)
{
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x18u);
	vi.cible = (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + ((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f810(void)
{
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + ((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f811(void)
{
	v30.ps = (uint16_t)(((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	V30_CYCLES_G(0x1Bu);
	vi.cible = (uint16_t)(((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
}

static void v30i_f812(void)
{
	V30_CYCLES_G(0xCu);
	vi.cible = (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + (((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u)) & 0xFFFFu)) & 0xFFFFu));
}

static void v30i_f813(void)
{
	v30.aw = (uint16_t)((v30.aw & 0xFF00u) | V30_ENTREE8(v30.dw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f814(void)
{
	v30.aw = V30_ENTREE16(v30.dw);
	const uint32_t t1_cycles = ((((v30.dw) & 1u)) ? 0xCu : 0x8u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f815(void)
{
	V30_SORTIE8(v30.dw, (uint32_t)(uint8_t)(v30.aw));
	V30_CYCLES_G(0x8u);
}

static void v30i_f816(void)
{
	V30_SORTIE16(v30.dw, v30.aw);
	const uint32_t t1_cycles = ((((v30.dw) & 1u)) ? 0xCu : 0x8u);
	V30_CYCLES_G(t1_cycles);
}

static void v30i_f817(void)
{
	V30_CYCLES_G(0x2u);
}

static void v30i_f818(void)
{
	v30_halte();
}

static void v30i_f819(void)
{
	v30.cy = (uint8_t)((uint32_t)(v30.cy == 0x0u));
	V30_CYCLES_G(0x2u);
}

static void v30i_f820(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_aw = v30.aw;
	const uint32_t t3_ok = v30_h_div8_ok(t2_aw, t1_operand);
	v30.cy = (uint8_t)(t3_ok);
	v30.ov = (uint8_t)(t3_ok);
	if ((uint32_t)(t3_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t4_quotient = v30_h_div8(t2_aw, t1_operand);
	v30.aw = (uint16_t)(((t3_ok) ? t4_quotient : v30.aw));
	V30_CYCLES_G(0x2Bu);
}

static void v30i_f821(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_aw = v30.aw;
	const uint32_t t3_ok = v30_h_divu8_ok(t2_aw, t1_operand);
	v30.cy = (uint8_t)(t3_ok);
	v30.ov = (uint8_t)(t3_ok);
	if ((uint32_t)(t3_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t4_quotient = v30_h_divu8(t2_aw, t1_operand);
	v30.aw = (uint16_t)(((t3_ok) ? t4_quotient : v30.aw));
	V30_CYCLES_G(0x19u);
}

static void v30i_f822(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(v30.aw)))) * (uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t1_operand)));
	v30.aw = (uint16_t)(t2_product);
	V30_CYCLES_G(0x2Fu);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t2_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t2_product, 0x8u))) != 0x0u));
}

static void v30i_f823(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint8_t)(v30.aw)) * t1_operand);
	v30.aw = (uint16_t)(t2_product);
	V30_CYCLES_G(0x1Eu);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t2_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t2_product, 0x8u))) != 0x0u));
}

static void v30i_f824(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30.cy = (uint8_t)((uint32_t)(t1_operand != 0x0u));
	const uint32_t t2_neg = (uint32_t)(uint8_t)(0u - t1_operand);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_neg, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_neg));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_neg));
	V30_CYCLES_G(0x2u);
}

static void v30i_f825(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)((uint32_t)(uint8_t)(~t1_operand)));
	V30_CYCLES_G(0x2u);
}

static void v30i_f826(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	(void)t1_operand;
}

static void v30i_f827(void)
{
	const uint32_t t1_operand = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_and = (t1_operand & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_and));
	V30_CYCLES_G(0x4u);
}

static void v30i_f828(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_div8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_div8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f829(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_divu8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_divu8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f830(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(v30.aw)))) * (uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm)));
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f831(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint8_t)(v30.aw)) * t2_rm);
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f832(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint8_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_neg, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_neg));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f833(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f834(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f835(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f836(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_div8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_div8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f837(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_divu8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_divu8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f838(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(v30.aw)))) * (uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm)));
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f839(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint8_t)(v30.aw)) * t2_rm);
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f840(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint8_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_neg, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_neg));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f841(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f842(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f843(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[1]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f844(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_div8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_div8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f845(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_divu8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_divu8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f846(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(v30.aw)))) * (uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm)));
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f847(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint8_t)(v30.aw)) * t2_rm);
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f848(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint8_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_neg, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_neg));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f849(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f850(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f851(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[0]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f852(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_div8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_div8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f853(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_divu8_ok(t3_aw, t2_rm);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_divu8(t3_aw, t2_rm);
	v30.aw = (uint16_t)(((t4_ok) ? t5_quotient : v30.aw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f854(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)((uint32_t)(uint8_t)(v30.aw)))) * (uint32_t)(uint16_t)((uint32_t)(int32_t)(int8_t)(uint8_t)(t2_rm)));
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f855(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)(uint16_t)((uint32_t)((uint32_t)(uint8_t)(v30.aw)) * t2_rm);
	v30.aw = (uint16_t)(t3_product);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
	v30.ov = (uint8_t)((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_product, 0x8u))) != 0x0u));
}

static void v30i_f856(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint8_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_neg, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_neg));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f857(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f858(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f859(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & (((uint32_t)vi.o[2]) & 0xFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_and, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_and));
	V30_CYCLES_G(0xBu);
}

static void v30i_f860(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_dw = v30.dw;
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_div16_ok(t2_dw, t3_aw, t1_operand);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_div16(t2_dw, t3_aw, t1_operand);
	v30.aw = (uint16_t)(((t4_ok) ? (uint32_t)(uint16_t)(t5_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t4_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x2Bu);
}

static void v30i_f861(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_dw = v30.dw;
	const uint32_t t3_aw = v30.aw;
	const uint32_t t4_ok = v30_h_divu16_ok(t2_dw, t3_aw, t1_operand);
	v30.cy = (uint8_t)(t4_ok);
	v30.ov = (uint8_t)(t4_ok);
	if ((uint32_t)(t4_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t5_quotient = v30_h_divu16(t2_dw, t3_aw, t1_operand);
	v30.aw = (uint16_t)(((t4_ok) ? (uint32_t)(uint16_t)(t5_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t4_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t5_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x19u);
}

static void v30i_f862(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(v30.aw))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t1_operand)));
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t2_product));
	const uint32_t t3_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t2_product, 0x10u)));
	v30.dw = (uint16_t)(t3_high);
	V30_CYCLES_G(0x2Fu);
	v30.cy = (uint8_t)((uint32_t)(t3_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t3_high != 0x0u));
}

static void v30i_f863(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_product = (uint32_t)((uint32_t)(v30.aw) * t1_operand);
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t2_product));
	const uint32_t t3_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t2_product, 0x10u)));
	v30.dw = (uint16_t)(t3_high);
	V30_CYCLES_G(0x1Eu);
	v30.cy = (uint8_t)((uint32_t)(t3_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t3_high != 0x0u));
}

static void v30i_f864(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30.cy = (uint8_t)((uint32_t)(t1_operand != 0x0u));
	const uint32_t t2_neg = (uint32_t)(uint16_t)(0u - t1_operand);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_neg, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_neg)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_neg));
	V30_CYCLES_G(0x2u);
}

static void v30i_f865(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)((uint32_t)(uint16_t)(~t1_operand)));
	V30_CYCLES_G(0x2u);
}

static void v30i_f866(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	(void)t1_operand;
}

static void v30i_f867(void)
{
	const uint32_t t1_operand = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_and = (t1_operand & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_and)));
	V30_CYCLES_G(0x4u);
}

static void v30i_f868(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_div16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_div16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f869(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_divu16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_divu16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f870(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(v30.aw))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm)));
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f871(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)(v30.aw) * t2_rm);
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f872(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint16_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_neg, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_neg)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f873(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)((uint32_t)(uint16_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f874(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f875(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f876(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_div16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_div16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f877(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_divu16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_divu16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f878(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(v30.aw))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm)));
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f879(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)(v30.aw) * t2_rm);
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f880(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint16_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_neg, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_neg)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f881(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)((uint32_t)(uint16_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f882(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f883(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & ((((uint32_t)vi.o[1] | ((uint32_t)vi.o[2] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f884(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_div16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_div16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f885(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_divu16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_divu16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f886(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(v30.aw))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm)));
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f887(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)(v30.aw) * t2_rm);
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f888(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint16_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_neg, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_neg)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f889(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)((uint32_t)(uint16_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f890(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f891(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f892(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_div16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_div16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x31u);
}

static void v30i_f893(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dw = v30.dw;
	const uint32_t t4_aw = v30.aw;
	const uint32_t t5_ok = v30_h_divu16_ok(t3_dw, t4_aw, t2_rm);
	v30.cy = (uint8_t)(t5_ok);
	v30.ov = (uint8_t)(t5_ok);
	if ((uint32_t)(t5_ok == 0x0u)) v30i_interruption((uint8_t)(0x0u), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	const uint32_t t6_quotient = v30_h_divu16(t3_dw, t4_aw, t2_rm);
	v30.aw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)(t6_quotient) : v30.aw));
	v30.dw = (uint16_t)(((t5_ok) ? (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t6_quotient, 0x10u))) : v30.dw));
	V30_CYCLES_G(0x1Fu);
}

static void v30i_f894(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)((uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(v30.aw))) * (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)(t2_rm)));
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x35u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f895(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_product = (uint32_t)((uint32_t)(v30.aw) * t2_rm);
	v30.aw = (uint16_t)((uint32_t)(uint16_t)(t3_product));
	const uint32_t t4_high = (uint32_t)(uint16_t)((uint32_t)(v30_shr32(t3_product, 0x10u)));
	v30.dw = (uint16_t)(t4_high);
	V30_CYCLES_G(0x24u);
	v30.cy = (uint8_t)((uint32_t)(t4_high != 0x0u));
	v30.ov = (uint8_t)((uint32_t)(t4_high != 0x0u));
}

static void v30i_f896(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.cy = (uint8_t)((uint32_t)(t2_rm != 0x0u));
	const uint32_t t3_neg = (uint32_t)(uint16_t)(0u - t2_rm);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_neg, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_neg == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_neg)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_neg));
	V30_CYCLES_G(0x10u);
}

static void v30i_f897(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)((uint32_t)(uint16_t)(~t2_rm)));
	V30_CYCLES_G(0x10u);
}

static void v30i_f898(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	(void)t2_rm;
}

static void v30i_f899(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_and = (t2_rm & ((((uint32_t)vi.o[2] | ((uint32_t)vi.o[3] << 8u))) & 0xFFFFu));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_and, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_and == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_and)));
	V30_CYCLES_G(0xBu);
}

static void v30i_f900(void)
{
	v30.cy = (uint8_t)(0x0u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f901(void)
{
	v30.cy = (uint8_t)(0x1u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f902(void)
{
	v30.ie = (uint8_t)(0x0u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f903(void)
{
	v30.ie = (uint8_t)(0x1u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f904(void)
{
	v30.dir = (uint8_t)(0x0u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f905(void)
{
	v30.dir = (uint8_t)(0x1u);
	V30_CYCLES_G(0x2u);
}

static void v30i_f906(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	(void)t1_value;
}

static void v30i_f907(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_dec = (uint32_t)(uint8_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x80u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_dec, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_dec));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_dec));
	V30_CYCLES_G(0x2u);
}

static void v30i_f908(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_inc = (uint32_t)(uint8_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7Fu));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t2_inc, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite(t2_inc));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_inc));
	V30_CYCLES_G(0x2u);
}

static void v30i_f909(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint8_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x80u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_dec, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_dec));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f910(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint8_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7Fu));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_inc, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_inc));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f911(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint8_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x80u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_dec, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_dec));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f912(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint8_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7Fu));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_inc, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_inc));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f913(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint8_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x80u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_dec, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_dec));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f914(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint8_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7Fu));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_inc, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_inc));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f915(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint8_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x80u));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_dec, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_dec));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f916(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint8_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7Fu));
	v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(t3_inc, 0x7u))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite(t3_inc));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f917(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	(void)t1_value;
}

static void v30i_f918(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t1_value));
	V30_CYCLES_G(0x4u);
}

static void v30i_f919(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_next = V30_LIRE16(((uint32_t)(((uint32_t)(v30.ea) & 0xF0000u)) | ((uint32_t)((uint32_t)((uint32_t)(v30.ea) + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t2_next);
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)(t1_value);
}

static void v30i_f920(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0xDu);
	vi.cible = (uint16_t)(t1_value);
}

static void v30i_f921(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_ps = v30.ps;
	const uint32_t t3_next = V30_LIRE16(((uint32_t)(((uint32_t)(v30.ea) & 0xF0000u)) | ((uint32_t)((uint32_t)((uint32_t)(v30.ea) + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t3_next);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t2_ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x10u);
	vi.cible = (uint16_t)(t1_value);
}

static void v30i_f922(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x10u);
	vi.cible = (uint16_t)(t1_value);
}

static void v30i_f923(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_dec = (uint32_t)(uint16_t)(t1_value - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_dec ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_dec)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_dec));
	V30_CYCLES_G(0x2u);
}

static void v30i_f924(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_inc = (uint32_t)(uint16_t)(t1_value + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t1_value == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t2_inc ^ t1_value)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t2_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t2_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t2_inc)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_inc));
	V30_CYCLES_G(0x2u);
}

static void v30i_f925(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t2_rm));
	V30_CYCLES_G(0x4u);
}

static void v30i_f926(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t3_next);
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f927(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f928(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_ps = v30.ps;
	const uint32_t t4_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t4_next);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t3_ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x1Au);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f929(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f930(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint16_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_dec)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f931(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint16_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_inc)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f932(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t2_rm));
	V30_CYCLES_G(0x4u);
}

static void v30i_f933(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t3_next);
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f934(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f935(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_ps = v30.ps;
	const uint32_t t4_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t4_next);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t3_ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x1Au);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f936(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f937(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint16_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_dec)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f938(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint16_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_inc)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f939(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t2_rm));
	V30_CYCLES_G(0x4u);
}

static void v30i_f940(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t3_next);
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f941(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f942(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_ps = v30.ps;
	const uint32_t t4_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t4_next);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t3_ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x1Au);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f943(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f944(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint16_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_dec)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f945(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint16_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_inc)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f946(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t2_rm));
	V30_CYCLES_G(0x4u);
}

static void v30i_f947(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t3_next);
	V30_CYCLES_G(0xFu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f948(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0xDu);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f949(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_ps = v30.ps;
	const uint32_t t4_next = V30_LIRE16(((uint32_t)((t1_ea & 0xF0000u)) | ((uint32_t)((uint32_t)(t1_ea + 0x2u)) & 0xFFFFu)));
	v30.ps = (uint16_t)(t4_next);
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)(t3_ps));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x1Au);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f950(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	v30.sp = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.sp) + 0xFFFEu));
	V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ss, 0x4u))) + v30.sp)) & 0xFFFFFu), (uint16_t)((((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x14u);
	vi.cible = (uint16_t)(t2_rm);
}

static void v30i_f951(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_dec = (uint32_t)(uint16_t)(t2_rm - 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x8000u));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_dec ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_dec, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_dec == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_dec)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_dec));
	V30_CYCLES_G(0x10u);
}

static void v30i_f952(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	const uint32_t t3_inc = (uint32_t)(uint16_t)(t2_rm + 0x1u);
	v30.ov = (uint8_t)((uint32_t)(t2_rm == 0x7FFFu));
	v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((t3_inc ^ t2_rm)) ^ 0x1u), 0x4u))) & 1u));
	v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(t3_inc, 0xFu))) & 1u));
	v30.z = (uint8_t)((uint32_t)(t3_inc == 0x0u));
	v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(t3_inc)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_inc));
	V30_CYCLES_G(0x10u);
}

static void v30i_f953(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	v30.z = (uint8_t)((uint32_t)((t1_value & (uint32_t)(uint8_t)(v30_shl32(0x1u, t2_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f954(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f955(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f956(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f957(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f958(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	v30.z = (uint8_t)((uint32_t)((t1_value & (uint32_t)(uint16_t)(v30_shl32(0x1u, t2_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f959(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f960(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f961(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f962(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x3u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f963(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t3_clr1 = (t1_value & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, t2_bit)))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_clr1));
}

static void v30i_f964(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_clr1));
}

static void v30i_f965(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_clr1));
}

static void v30i_f966(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_clr1));
}

static void v30i_f967(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_clr1));
}

static void v30i_f968(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t3_clr1 = (t1_value & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, t2_bit)))));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_clr1));
}

static void v30i_f969(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_clr1));
}

static void v30i_f970(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_clr1));
}

static void v30i_f971(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_clr1));
}

static void v30i_f972(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_clr1));
}

static void v30i_f973(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t3_set1 = (t1_value | (uint32_t)(uint8_t)(v30_shl32(0x1u, t2_bit)));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_set1));
}

static void v30i_f974(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_set1));
}

static void v30i_f975(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_set1));
}

static void v30i_f976(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_set1));
}

static void v30i_f977(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_set1));
}

static void v30i_f978(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t3_set1 = (t1_value | (uint32_t)(uint16_t)(v30_shl32(0x1u, t2_bit)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_set1));
}

static void v30i_f979(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_set1));
}

static void v30i_f980(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_set1));
}

static void v30i_f981(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_set1));
}

static void v30i_f982(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_set1));
}

static void v30i_f983(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t3_not1 = (t1_value ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, t2_bit)));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t3_not1));
}

static void v30i_f984(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_not1));
}

static void v30i_f985(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_not1));
}

static void v30i_f986(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_not1));
}

static void v30i_f987(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0x7u);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t4_not1));
}

static void v30i_f988(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t2_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t3_not1 = (t1_value ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, t2_bit)));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t3_not1));
}

static void v30i_f989(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_not1));
}

static void v30i_f990(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_not1));
}

static void v30i_f991(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_not1));
}

static void v30i_f992(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	const uint32_t t3_bit = ((uint32_t)((uint32_t)(uint8_t)(v30.cw)) & 0xFu);
	const uint32_t t4_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, t3_bit)));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t4_not1));
}

static void v30i_f993(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t1_value & (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f994(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f995(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0x7u)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f996(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f997(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f998(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t1_value & (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f999(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f1000(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0xFu)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f1001(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f1002(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x4u);
	v30.z = (uint8_t)((uint32_t)((t2_rm & (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu)))) == 0x0u));
	v30.cy = (uint8_t)(0x0u);
	v30.ov = (uint8_t)(0x0u);
}

static void v30i_f1003(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_clr1 = (t1_value & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_clr1));
}

static void v30i_f1004(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_clr1));
}

static void v30i_f1005(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0x7u)) & 0xFFu))))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_clr1));
}

static void v30i_f1006(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_clr1));
}

static void v30i_f1007(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint8_t)(~(uint32_t)((uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_clr1));
}

static void v30i_f1008(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t2_clr1 = (t1_value & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))))));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_clr1));
}

static void v30i_f1009(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_clr1));
}

static void v30i_f1010(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0xFu)) & 0xFFu))))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_clr1));
}

static void v30i_f1011(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_clr1));
}

static void v30i_f1012(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x6u);
	const uint32_t t3_clr1 = (t2_rm & (uint32_t)(uint16_t)(~(uint32_t)((uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_clr1));
}

static void v30i_f1013(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_set1 = (t1_value | (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_set1));
}

static void v30i_f1014(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_set1));
}

static void v30i_f1015(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_set1));
}

static void v30i_f1016(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_set1));
}

static void v30i_f1017(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_set1));
}

static void v30i_f1018(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_set1 = (t1_value | (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_set1));
}

static void v30i_f1019(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_set1));
}

static void v30i_f1020(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_set1));
}

static void v30i_f1021(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_set1));
}

static void v30i_f1022(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_set1 = (t2_rm | (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_set1));
}

static void v30i_f1023(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_not1 = (t1_value ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(t2_not1));
}

static void v30i_f1024(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_not1));
}

static void v30i_f1025(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_not1));
}

static void v30i_f1026(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_not1));
}

static void v30i_f1027(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint8_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0x7u)) & 0xFFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(t3_not1));
}

static void v30i_f1028(void)
{
	const uint32_t t1_value = v30i_r16(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t2_not1 = (t1_value ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))));
	v30i_ecrire16(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint16_t)(t2_not1));
}

static void v30i_f1029(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_not1));
}

static void v30i_f1030(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[1] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_not1));
}

static void v30i_f1031(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[0] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_not1));
}

static void v30i_f1032(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE16((t1_ea & 0xFFFFFu));
	V30_CYCLES_G(0x5u);
	const uint32_t t3_not1 = (t2_rm ^ (uint32_t)(uint16_t)(v30_shl32(0x1u, ((((uint32_t)vi.o[2] & 0xFu)) & 0xFFu))));
	V30_ECRIRE16((t1_ea & 0xFFFFFu), (uint16_t)(t3_not1));
}

static void v30i_f1033(void)
{
	v30_add4s(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	V30_CYCLES_G(0x7u);
}

static void v30i_f1034(void)
{
	v30_sub4s(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	V30_CYCLES_G(0x7u);
}

static void v30i_f1035(void)
{
	v30_cmp4s(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	V30_CYCLES_G(0x7u);
}

static void v30i_f1036(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t3_rol4 = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t1_value, 0x4u))) | (t2_al & 0xFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t2_al & 0xF0u)) | ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t3_rol4, 0x8u)))) & 0xFu))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)((uint32_t)(uint8_t)(t3_rol4)));
	V30_CYCLES_G(0xDu);
}

static void v30i_f1037(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t4_rol4 = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x4u))) | (t3_al & 0xFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t4_rol4, 0x8u)))) & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(t4_rol4)));
	V30_CYCLES_G(0x1Cu);
}

static void v30i_f1038(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t4_rol4 = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x4u))) | (t3_al & 0xFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t4_rol4, 0x8u)))) & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(t4_rol4)));
	V30_CYCLES_G(0x1Cu);
}

static void v30i_f1039(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t4_rol4 = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x4u))) | (t3_al & 0xFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t4_rol4, 0x8u)))) & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(t4_rol4)));
	V30_CYCLES_G(0x1Cu);
}

static void v30i_f1040(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	const uint32_t t4_rol4 = ((uint32_t)((uint32_t)(uint16_t)(v30_shl32(t2_rm, 0x4u))) | (t3_al & 0xFu));
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(t4_rol4, 0x8u)))) & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(t4_rol4)));
	V30_CYCLES_G(0x1Cu);
}

static void v30i_f1041(void)
{
	const uint32_t t1_value = v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu));
	const uint32_t t2_al = (uint32_t)(uint8_t)(v30.aw);
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t2_al & 0xF0u)) | (t1_value & 0xFu))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(v30_shl32((t2_al & 0xFu), 0x4u))) | (uint32_t)(uint8_t)(v30_shr32(t1_value, 0x4u)))));
	V30_CYCLES_G(0x11u);
}

static void v30i_f1042(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | (t2_rm & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(v30_shl32((t3_al & 0xFu), 0x4u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x4u)))));
	V30_CYCLES_G(0x20u);
}

static void v30i_f1043(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | (t2_rm & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(v30_shl32((t3_al & 0xFu), 0x4u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x4u)))));
	V30_CYCLES_G(0x20u);
}

static void v30i_f1044(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | (t2_rm & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(v30_shl32((t3_al & 0xFu), 0x4u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x4u)))));
	V30_CYCLES_G(0x20u);
}

static void v30i_f1045(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_rm = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_al = (uint32_t)(uint8_t)(v30.aw);
	v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | ((uint32_t)((t3_al & 0xF0u)) | (t2_rm & 0xFu))));
	V30_ECRIRE8((t1_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(v30_shl32((t3_al & 0xFu), 0x4u))) | (uint32_t)(uint8_t)(v30_shr32(t2_rm, 0x4u)))));
	V30_CYCLES_G(0x20u);
}

static void v30i_f1046(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, t2_length);
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t4_cycles = ((t3_odd) ? 0x71u : 0x75u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f1047(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, t2_length);
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x71u : 0x75u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1048(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, t2_length);
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x71u : 0x75u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1049(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, t2_length);
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x71u : 0x75u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1050(void)
{
	const uint32_t t1_offset = ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(v30.dw, 0x8u)))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, t2_length);
	const uint32_t t4_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x71u : 0x75u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1051(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, t2_length, ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t4_cycles = ((t3_odd) ? 0x3Bu : 0x37u);
	V30_CYCLES_G(t4_cycles);
}

static void v30i_f1052(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, t2_length, ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x3Bu : 0x37u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1053(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, t2_length, ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x3Bu : 0x37u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1054(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, t2_length, ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t4_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x3Bu : 0x37u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1055(void)
{
	const uint32_t t1_offset = ((uint32_t)((uint32_t)(uint8_t)((uint32_t)(uint16_t)(v30_shr32(v30.dw, 0x8u)))) & 0xFu);
	const uint32_t t2_length = (uint32_t)(uint8_t)((uint32_t)(((uint32_t)(v30i_r8((((((uint32_t)vi.modrm >> 3) & 7u)) & 0xFFu))) & 0xFu)) + 0x1u);
	const uint32_t t3_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, t2_length, ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t4_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t4_ea;
	V30_ECRIRE8((t4_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + t2_length)) & 0xFu)));
	const uint32_t t5_cycles = ((t3_odd) ? 0x3Bu : 0x37u);
	V30_CYCLES_G(t5_cycles);
}

static void v30i_f1056(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_odd = ((v30.iy) & 1u);
	v30i_ins(t1_offset, (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t3_cycles = ((t2_odd) ? 0x67u : 0x57u);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f1057(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.iy) & 1u);
	v30i_ins(t3_offset, (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[3] | ((uint32_t)vi.o[4] << 8u))) & 0xFFFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x67u : 0x57u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1058(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.iy) & 1u);
	v30i_ins(t3_offset, (((((uint32_t)vi.o[1] & 0xFu) + 0x1u)) & 0xFFu));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[1] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x67u : 0x57u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1059(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.iy) & 1u);
	v30i_ins(t3_offset, (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x67u : 0x57u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1060(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.iy) & 1u);
	v30i_ins(t3_offset, (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[3] | ((uint32_t)vi.o[4] << 8u))) & 0xFFFFu));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x67u : 0x57u);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1061(void)
{
	const uint32_t t1_offset = ((uint32_t)(v30i_r8(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) & 0xFu);
	const uint32_t t2_odd = ((v30.ix) & 1u);
	v30i_ext(t1_offset, (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu), ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	v30i_ecrire8(((((uint32_t)vi.modrm & 7u)) & 0xFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t1_offset + (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t3_cycles = ((t2_odd) ? 0x34u : 0x2Cu);
	V30_CYCLES_G(t3_cycles);
}

static void v30i_f1062(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.ix) & 1u);
	v30i_ext(t3_offset, (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu), ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((uint32_t)vi.o[3] | ((uint32_t)vi.o[4] << 8u))) & 0xFFFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x34u : 0x2Cu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1063(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[0]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.ix) & 1u);
	v30i_ext(t3_offset, (((((uint32_t)vi.o[1] & 0xFu) + 0x1u)) & 0xFFu), ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + (uint32_t)(uint16_t)((uint32_t)(v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + ((((((((uint32_t)vi.o[2]) & 0xFFu) ^ 0x80u) - 0x80u) & 0xFFFFu)) & 0xFFFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[1] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x34u : 0x2Cu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1064(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.ix) & 1u);
	v30i_ext(t3_offset, (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu), ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(v30i_base(((((uint32_t)vi.modrm & 7u)) & 0xFFu))) + v30i_eo(((((uint32_t)vi.modrm & 7u)) & 0xFFu)));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[0] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x34u : 0x2Cu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1065(void)
{
	const uint32_t t1_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[0] | ((uint32_t)vi.o[1] << 8u))) & 0xFFFFu));
	v30.ea = t1_ea;
	const uint32_t t2_offset = V30_LIRE8((t1_ea & 0xFFFFFu));
	const uint32_t t3_offset = (t2_offset & 0xFu);
	const uint32_t t4_odd = ((v30.ix) & 1u);
	v30i_ext(t3_offset, (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu), ((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u))));
	const uint32_t t5_ea = (uint32_t)((uint32_t)(((((uint32_t)vi.prefixe)) ? vi.base : (uint32_t)(v30_shl32(v30.ds0, 0x4u)))) + ((((uint32_t)vi.o[3] | ((uint32_t)vi.o[4] << 8u))) & 0xFFFFu));
	v30.ea = t5_ea;
	V30_ECRIRE8((t5_ea & 0xFFFFFu), (uint8_t)(((uint32_t)((uint32_t)(uint8_t)(t3_offset + (((((uint32_t)vi.o[2] & 0xFu) + 0x1u)) & 0xFFu))) & 0xFu)));
	const uint32_t t6_cycles = ((t4_odd) ? 0x34u : 0x2Cu);
	V30_CYCLES_G(t6_cycles);
}

static void v30i_f1066(void)
{
	V30_CYCLES_G(0xCu);
}

static void v30i_f1067(void)
{
	v30i_brkem((uint8_t)((((uint32_t)vi.o[0]) & 0xFFu)), (uint16_t)((((((((((uint32_t)vi.ipo + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu) + 0x1u) & 0xFFFFu)) & 0xFFFFu)));
	V30_CYCLES_G(0x32u);
}

#define V30I_NOMBRE_FORMES 1068
static const v30i_forme V30I_FORMES[V30I_NOMBRE_FORMES] = {
	{ v30i_f0, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f2, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f3, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f4, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f5, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f6, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f7, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f8, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f9, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f10, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f11, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f12, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f13, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f14, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f15, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f16, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f17, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f18, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f19, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f20, 2, V30I_SUIVANTE },
	{ v30i_f21, 3, V30I_SUIVANTE },
	{ v30i_f22, 1, V30I_SUIVANTE },
	{ v30i_f23, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f24, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f25, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f26, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f27, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f28, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f29, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f30, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f31, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f32, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f33, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f34, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f35, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f36, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f37, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f38, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f39, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f40, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f41, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f42, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f43, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f44, 2, V30I_SUIVANTE },
	{ v30i_f45, 3, V30I_SUIVANTE },
	{ v30i_f46, 1, V30I_SUIVANTE },
	{ v30i_f47, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f48, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f49, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f50, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f51, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f52, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f53, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f54, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f55, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f56, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f57, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f58, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f59, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f60, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f61, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f62, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f63, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f64, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f65, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f66, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f67, 2, V30I_SUIVANTE },
	{ v30i_f68, 3, V30I_SUIVANTE },
	{ v30i_f69, 1, V30I_SUIVANTE },
	{ v30i_f70, 1, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f71, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f72, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f73, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f74, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f75, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f76, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f77, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f78, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f79, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f80, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f81, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f82, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f83, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f84, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f85, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f86, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f87, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f88, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f89, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f90, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f91, 2, V30I_SUIVANTE },
	{ v30i_f92, 3, V30I_SUIVANTE },
	{ v30i_f93, 1, V30I_SUIVANTE },
	{ v30i_f94, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f95, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f96, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f97, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f98, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f99, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f100, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f101, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f102, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f103, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f104, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f105, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f106, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f107, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f108, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f109, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f110, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f111, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f112, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f113, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f114, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f115, 2, V30I_SUIVANTE },
	{ v30i_f116, 3, V30I_SUIVANTE },
	{ v30i_f117, 1, V30I_SUIVANTE },
	{ v30i_f118, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f119, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f120, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f121, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f122, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f123, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f124, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f125, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f126, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f127, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f128, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f129, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f130, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f131, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f132, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f133, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f134, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f135, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f136, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f137, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f138, 2, V30I_SUIVANTE },
	{ v30i_f139, 3, V30I_SUIVANTE },
	{ v30i_f140, 1, V30I_SUIVANTE },
	{ v30i_f141, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f142, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f143, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f144, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f145, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f146, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f147, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f148, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f149, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f150, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f151, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f152, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f153, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f154, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f155, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f156, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f157, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f158, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f159, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f160, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f161, 2, V30I_SUIVANTE },
	{ v30i_f162, 3, V30I_SUIVANTE },
	{ v30i_f163, 1, V30I_SUIVANTE },
	{ v30i_f164, 2, V30I_SUIVANTE },
	{ v30i_f165, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f166, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f167, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f168, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f169, 2, V30I_SUIVANTE },
	{ v30i_f170, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f171, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f172, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f173, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f174, 2, V30I_SUIVANTE },
	{ v30i_f175, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f176, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f177, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f178, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f179, 2, V30I_SUIVANTE },
	{ v30i_f180, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f181, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f182, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f183, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f184, 2, V30I_SUIVANTE },
	{ v30i_f185, 3, V30I_SUIVANTE },
	{ v30i_f186, 1, V30I_SUIVANTE },
	{ v30i_f187, 1, V30I_SUIVANTE },
	{ v30i_f188, 1, V30I_SUIVANTE },
	{ v30i_f189, 1, V30I_SUIVANTE },
	{ v30i_f190, 1, V30I_SUIVANTE },
	{ v30i_f191, 1, V30I_SUIVANTE },
	{ v30i_f192, 1, V30I_SUIVANTE },
	{ v30i_f193, 1, V30I_SUIVANTE },
	{ v30i_f194, 1, V30I_SUIVANTE },
	{ v30i_f195, 1, V30I_SUIVANTE },
	{ v30i_f196, 1, V30I_SUIVANTE },
	{ v30i_f197, 1, V30I_SUIVANTE },
	{ v30i_f198, 1, V30I_SUIVANTE },
	{ v30i_f199, 1, V30I_SUIVANTE },
	{ v30i_f200, 1, V30I_SUIVANTE },
	{ v30i_f201, 1, V30I_SUIVANTE },
	{ v30i_f202, 1, V30I_SUIVANTE },
	{ v30i_f203, 1, V30I_SUIVANTE },
	{ v30i_f204, 1, V30I_SUIVANTE },
	{ v30i_f205, 1, V30I_SUIVANTE },
	{ v30i_f206, 1, V30I_SUIVANTE },
	{ v30i_f207, 1, V30I_SUIVANTE },
	{ v30i_f208, 1, V30I_SUIVANTE },
	{ v30i_f209, 1, V30I_SUIVANTE },
	{ v30i_f210, 1, V30I_SUIVANTE },
	{ v30i_f211, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f212, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f213, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f214, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f215, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f216, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f217, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f218, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f219, 1, V30I_SUIVANTE },
	{ v30i_f220, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f221, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f222, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f223, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f224, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f225, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f226, 1, V30I_SUIVANTE },
	{ v30i_f227, 3, V30I_SUIVANTE },
	{ v30i_f228, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f229, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f230, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f231, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f232, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f233, 2, V30I_SUIVANTE },
	{ v30i_f234, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f235, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f236, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f237, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f238, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f239, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f240, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f241, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f242, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f243, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f244, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f245, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f246, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f247, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f248, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f249, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f250, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f251, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f252, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f253, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f254, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f255, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f256, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f257, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f258, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f259, 3, V30I_SUIVANTE },
	{ v30i_f260, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f261, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f262, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f263, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f264, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f265, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f266, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f267, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f268, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f269, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f270, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f271, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f272, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f273, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f274, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f275, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f276, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f277, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f278, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f279, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f280, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f281, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f282, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f283, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f284, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f285, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f286, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f287, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f288, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f289, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f290, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f291, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f292, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f293, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f294, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f295, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f296, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f297, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f298, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f299, 4, V30I_SUIVANTE },
	{ v30i_f300, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f301, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f302, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f303, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f304, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f305, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f306, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f307, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f308, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f309, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f310, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f311, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f312, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f313, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f314, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f315, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f316, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f317, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f318, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f319, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f320, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f321, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f322, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f323, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f324, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f325, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f326, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f327, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f328, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f329, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f330, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f331, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f332, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f333, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f334, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f335, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f336, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f337, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f338, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f339, 3, V30I_SUIVANTE },
	{ v30i_f340, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f341, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f342, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f343, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f344, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f345, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f346, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f347, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f348, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f349, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f350, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f351, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f352, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f353, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f354, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f355, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f356, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f357, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f358, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f359, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f360, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f361, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f362, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f363, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f364, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f365, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f366, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f367, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f368, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f369, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f370, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f371, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f372, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f373, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f374, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f375, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f376, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f377, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f378, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f379, 2, V30I_SUIVANTE },
	{ v30i_f380, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f381, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f382, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f383, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f384, 2, V30I_SUIVANTE },
	{ v30i_f385, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f386, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f387, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f388, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f389, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f390, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f391, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f392, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f393, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f394, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f395, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f396, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f397, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f398, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f399, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f400, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f401, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f402, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f403, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f404, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f405, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f406, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f407, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f408, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f409, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f410, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f411, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f412, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f413, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f414, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f415, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f416, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f417, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f418, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f419, 2, V30I_SUIVANTE },
	{ v30i_f420, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f421, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f422, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f423, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f424, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f425, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f426, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f427, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f428, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f429, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f430, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f431, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f432, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f433, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f434, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f435, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f436, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f437, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f438, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f439, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f440, 2, V30I_SUIVANTE },
	{ v30i_f441, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f442, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f443, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f444, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f445, 2, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f446, 2, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f447, 2, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f448, 2, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f449, 2, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f450, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f451, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f452, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f453, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f454, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f455, 3, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f456, 3, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f457, 3, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f458, 3, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f459, 3, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f460, 2, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f461, 2, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f462, 2, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f463, 2, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f464, 2, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f465, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f466, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f467, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f468, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f469, 4, V30I_SUIVANTE | V30I_LIT | V30I_PROTEGE },
	{ v30i_f470, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f471, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f472, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f473, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f474, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f475, 1, V30I_SUIVANTE },
	{ v30i_f476, 1, V30I_SUIVANTE },
	{ v30i_f477, 1, V30I_SUIVANTE },
	{ v30i_f478, 1, V30I_SUIVANTE },
	{ v30i_f479, 1, V30I_SUIVANTE },
	{ v30i_f480, 1, V30I_SUIVANTE },
	{ v30i_f481, 1, V30I_SUIVANTE },
	{ v30i_f482, 1, V30I_SUIVANTE },
	{ v30i_f483, 1, V30I_SUIVANTE },
	{ v30i_f484, 1, V30I_SUIVANTE },
	{ v30i_f485, 5, V30I_APPEL | V30I_VIDE },
	{ v30i_f486, 1, V30I_SUIVANTE },
	{ v30i_f487, 1, V30I_SUIVANTE },
	{ v30i_f488, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f489, 1, V30I_SUIVANTE },
	{ v30i_f490, 1, V30I_SUIVANTE },
	{ v30i_f491, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f492, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f493, 3, V30I_SUIVANTE },
	{ v30i_f494, 3, V30I_SUIVANTE },
	{ v30i_f495, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f496, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f497, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f498, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f499, 2, V30I_SUIVANTE },
	{ v30i_f500, 3, V30I_SUIVANTE },
	{ v30i_f501, 1, V30I_SUIVANTE },
	{ v30i_f502, 1, V30I_SUIVANTE },
	{ v30i_f503, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f504, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f505, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f506, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f507, 2, V30I_SUIVANTE },
	{ v30i_f508, 2, V30I_SUIVANTE },
	{ v30i_f509, 2, V30I_SUIVANTE },
	{ v30i_f510, 2, V30I_SUIVANTE },
	{ v30i_f511, 2, V30I_SUIVANTE },
	{ v30i_f512, 2, V30I_SUIVANTE },
	{ v30i_f513, 2, V30I_SUIVANTE },
	{ v30i_f514, 2, V30I_SUIVANTE },
	{ v30i_f515, 3, V30I_SUIVANTE },
	{ v30i_f516, 3, V30I_SUIVANTE },
	{ v30i_f517, 3, V30I_SUIVANTE },
	{ v30i_f518, 3, V30I_SUIVANTE },
	{ v30i_f519, 3, V30I_SUIVANTE },
	{ v30i_f520, 3, V30I_SUIVANTE },
	{ v30i_f521, 3, V30I_SUIVANTE },
	{ v30i_f522, 3, V30I_SUIVANTE },
	{ v30i_f523, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f524, 3, V30I_SUIVANTE },
	{ v30i_f525, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f526, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f527, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f528, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f529, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f530, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f531, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f532, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f533, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f534, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f535, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f536, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f537, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f538, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f539, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f540, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f541, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f542, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f543, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f544, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f545, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f546, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f547, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f548, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f549, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f550, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f551, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f552, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f553, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f554, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f555, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f556, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f557, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f558, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f559, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f560, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f561, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f562, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f563, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f564, 3, V30I_SUIVANTE },
	{ v30i_f565, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f566, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f567, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f568, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f569, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f570, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f571, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f572, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f573, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f574, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f575, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f576, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f577, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f578, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f579, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f580, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f581, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f582, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f583, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f584, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f585, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f586, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f587, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f588, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f589, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f590, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f591, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f592, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f593, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f594, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f595, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f596, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f597, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f598, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f599, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f600, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f601, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f602, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f603, 3, V30I_RETOUR | V30I_LIT | V30I_VIDE },
	{ v30i_f604, 1, V30I_RETOUR | V30I_LIT | V30I_VIDE },
	{ v30i_f605, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f606, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f607, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f608, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f609, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f610, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f611, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f612, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f613, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f614, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f615, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f616, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f617, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f618, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f619, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f620, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f621, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f622, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f623, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f624, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f625, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f626, 3, V30I_RETOUR | V30I_LIT | V30I_VIDE },
	{ v30i_f627, 1, V30I_RETOUR | V30I_LIT | V30I_VIDE },
	{ v30i_f628, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f629, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f630, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f631, 1, V30I_RETOUR | V30I_LIT | V30I_VIDE },
	{ v30i_f632, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f633, 2, V30I_SUIVANTE },
	{ v30i_f634, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f635, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f636, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f637, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f638, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f639, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f640, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f641, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f642, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f643, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f644, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f645, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f646, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f647, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f648, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f649, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f650, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f651, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f652, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f653, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f654, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f655, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f656, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f657, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f658, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f659, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f660, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f661, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f662, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f663, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f664, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f665, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f666, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f667, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f668, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f669, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f670, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f671, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f672, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f673, 2, V30I_SUIVANTE },
	{ v30i_f674, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f675, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f676, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f677, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f678, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f679, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f680, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f681, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f682, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f683, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f684, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f685, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f686, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f687, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f688, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f689, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f690, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f691, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f692, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f693, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f694, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f695, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f696, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f697, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f698, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f699, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f700, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f701, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f702, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f703, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f704, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f705, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f706, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f707, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f708, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f709, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f710, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f711, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f712, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f713, 2, V30I_SUIVANTE },
	{ v30i_f714, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f715, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f716, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f717, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f718, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f719, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f720, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f721, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f722, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f723, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f724, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f725, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f726, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f727, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f728, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f729, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f730, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f731, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f732, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f733, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f734, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f735, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f736, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f737, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f738, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f739, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f740, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f741, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f742, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f743, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f744, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f745, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f746, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f747, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f748, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f749, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f750, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f751, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f752, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f753, 2, V30I_SUIVANTE },
	{ v30i_f754, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f755, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f756, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f757, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f758, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f759, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f760, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f761, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f762, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f763, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f764, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f765, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f766, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f767, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f768, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f769, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f770, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f771, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f772, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f773, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f774, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f775, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f776, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f777, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f778, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f779, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f780, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f781, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f782, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f783, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f784, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f785, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f786, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f787, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f788, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f789, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f790, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f791, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f792, 2, V30I_SUIVANTE },
	{ v30i_f793, 2, V30I_SUIVANTE },
	{ v30i_f794, 1, V30I_SUIVANTE },
	{ v30i_f795, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f796, 2, V30I_SUIVANTE },
	{ v30i_f797, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f798, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f799, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f800, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f801, 2, V30I_SAUT },
	{ v30i_f802, 2, V30I_SAUT },
	{ v30i_f803, 2, V30I_SAUT },
	{ v30i_f804, 2, V30I_SAUT },
	{ v30i_f805, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f806, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f807, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f808, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f809, 3, V30I_APPEL | V30I_VIDE },
	{ v30i_f810, 3, V30I_SAUT | V30I_VIDE },
	{ v30i_f811, 5, V30I_SAUT | V30I_VIDE },
	{ v30i_f812, 2, V30I_SAUT },
	{ v30i_f813, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f814, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f815, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f816, 1, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f817, 1, V30I_SUIVANTE | V30I_PROTEGE },
	{ v30i_f818, 1, V30I_HALTE | V30I_LIT },
	{ v30i_f819, 1, V30I_SUIVANTE },
	{ v30i_f820, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f821, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f822, 2, V30I_SUIVANTE },
	{ v30i_f823, 2, V30I_SUIVANTE },
	{ v30i_f824, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f825, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f826, 2, V30I_SUIVANTE },
	{ v30i_f827, 3, V30I_SUIVANTE },
	{ v30i_f828, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f829, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f830, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f831, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f832, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f833, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f834, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f835, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f836, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f837, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f838, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f839, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f840, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f841, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f842, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f843, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f844, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f845, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f846, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f847, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f848, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f849, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f850, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f851, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f852, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f853, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f854, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f855, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f856, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f857, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f858, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f859, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f860, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f861, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f862, 2, V30I_SUIVANTE },
	{ v30i_f863, 2, V30I_SUIVANTE },
	{ v30i_f864, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f865, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f866, 2, V30I_SUIVANTE },
	{ v30i_f867, 4, V30I_SUIVANTE },
	{ v30i_f868, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f869, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f870, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f871, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f872, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f873, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f874, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f875, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f876, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f877, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f878, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f879, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f880, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f881, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f882, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f883, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f884, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f885, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f886, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f887, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f888, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f889, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f890, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f891, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f892, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f893, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f894, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f895, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f896, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f897, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f898, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f899, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f900, 1, V30I_SUIVANTE },
	{ v30i_f901, 1, V30I_SUIVANTE },
	{ v30i_f902, 1, V30I_SUIVANTE },
	{ v30i_f903, 1, V30I_SUIVANTE },
	{ v30i_f904, 1, V30I_SUIVANTE },
	{ v30i_f905, 1, V30I_SUIVANTE },
	{ v30i_f906, 2, V30I_SUIVANTE },
	{ v30i_f907, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f908, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f909, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f910, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f911, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f912, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f913, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f914, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f915, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f916, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f917, 2, V30I_SUIVANTE },
	{ v30i_f918, 2, V30I_SUIVANTE },
	{ v30i_f919, 2, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f920, 2, V30I_SAUT | V30I_VIDE },
	{ v30i_f921, 2, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f922, 2, V30I_APPEL | V30I_VIDE },
	{ v30i_f923, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f924, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f925, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f926, 4, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f927, 4, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f928, 4, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f929, 4, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f930, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f931, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f932, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f933, 3, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f934, 3, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f935, 3, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f936, 3, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f937, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f938, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f939, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f940, 2, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f941, 2, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f942, 2, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f943, 2, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f944, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f945, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f946, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f947, 4, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f948, 4, V30I_SAUT | V30I_LIT | V30I_VIDE },
	{ v30i_f949, 4, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f950, 4, V30I_APPEL | V30I_LIT | V30I_VIDE },
	{ v30i_f951, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f952, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f953, 3, V30I_SUIVANTE },
	{ v30i_f954, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f955, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f956, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f957, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f958, 3, V30I_SUIVANTE },
	{ v30i_f959, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f960, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f961, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f962, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f963, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f964, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f965, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f966, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f967, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f968, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f969, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f970, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f971, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f972, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f973, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f974, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f975, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f976, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f977, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f978, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f979, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f980, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f981, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f982, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f983, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f984, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f985, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f986, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f987, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f988, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f989, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f990, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f991, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f992, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f993, 4, V30I_SUIVANTE },
	{ v30i_f994, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f995, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f996, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f997, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f998, 4, V30I_SUIVANTE },
	{ v30i_f999, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1000, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1001, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1002, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1003, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1004, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1005, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1006, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1007, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1008, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1009, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1010, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1011, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1012, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1013, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1014, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1015, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1016, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1017, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1018, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1019, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1020, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1021, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1022, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1023, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1024, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1025, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1026, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1027, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1028, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1029, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1030, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1031, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1032, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1033, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1034, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1035, 2, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1036, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1037, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1038, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1039, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1040, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1041, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1042, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1043, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1044, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1045, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1046, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1047, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1048, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1049, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1050, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1051, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1052, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1053, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1054, 3, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1055, 5, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1056, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1057, 8, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1058, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1059, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1060, 8, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1061, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1062, 8, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1063, 6, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1064, 4, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1065, 8, V30I_SUIVANTE | V30I_LIT },
	{ v30i_f1066, 2, V30I_SUIVANTE },
	{ v30i_f1067, 3, V30I_SUIVANTE | V30I_LIT },
};

static const uint16_t V30I_OPCODES[256] = {
	V30I_MODRM | 0, V30I_MODRM | 1, V30I_MODRM | 2, V30I_MODRM | 3, 20, 21, 22, 23,
	V30I_MODRM | 4, V30I_MODRM | 5, V30I_MODRM | 6, V30I_MODRM | 7, 44, 45, 46, V30I_HORS,
	V30I_MODRM | 8, V30I_MODRM | 9, V30I_MODRM | 10, V30I_MODRM | 11, 67, 68, 69, 70,
	V30I_MODRM | 12, V30I_MODRM | 13, V30I_MODRM | 14, V30I_MODRM | 15, 91, 92, 93, 94,
	V30I_MODRM | 16, V30I_MODRM | 17, V30I_MODRM | 18, V30I_MODRM | 19, 115, 116, V30I_HORS, 117,
	V30I_MODRM | 20, V30I_MODRM | 21, V30I_MODRM | 22, V30I_MODRM | 23, 138, 139, V30I_HORS, 140,
	V30I_MODRM | 24, V30I_MODRM | 25, V30I_MODRM | 26, V30I_MODRM | 27, 161, 162, V30I_HORS, 163,
	V30I_MODRM | 28, V30I_MODRM | 29, V30I_MODRM | 30, V30I_MODRM | 31, 184, 185, V30I_HORS, 186,
	187, 188, 189, 190, 191, 192, 193, 194,
	195, 196, 197, 198, 199, 200, 201, 202,
	203, 204, 205, 206, 207, 208, 209, 210,
	211, 212, 213, 214, 215, 216, 217, 218,
	219, 220, V30I_MODRM | 32, 226, V30I_HORS, V30I_HORS, 226, 226,
	227, V30I_MODRM | 33, 233, V30I_MODRM | 34, 239, 240, 241, 242,
	243, 244, 245, 246, 247, 248, 249, 250,
	251, 252, 253, 254, 255, 256, 257, 258,
	V30I_MODRM | 35, V30I_MODRM | 36, V30I_MODRM | 37, V30I_MODRM | 38, V30I_MODRM | 39, V30I_MODRM | 40, V30I_MODRM | 41, V30I_MODRM | 42,
	V30I_MODRM | 43, V30I_MODRM | 44, V30I_MODRM | 45, V30I_MODRM | 46, V30I_MODRM | 47, V30I_MODRM | 48, V30I_MODRM | 49, V30I_MODRM | 50,
	475, 476, 477, 478, 479, 480, 481, 482,
	483, 484, 485, 486, 487, 488, 489, 490,
	491, 492, 493, 494, 495, 496, 497, 498,
	499, 500, 501, 502, 503, 504, 505, 506,
	507, 508, 509, 510, 511, 512, 513, 514,
	515, 516, 517, 518, 519, 520, 521, 522,
	V30I_MODRM | 51, V30I_MODRM | 52, 603, 604, V30I_MODRM | 53, V30I_MODRM | 54, V30I_MODRM | 55, V30I_MODRM | 56,
	V30I_HORS, 625, 626, 627, 628, 629, 630, 631,
	V30I_MODRM | 57, V30I_MODRM | 58, V30I_MODRM | 59, V30I_MODRM | 60, 792, 793, 794, 795,
	V30I_MODRM | 61, V30I_MODRM | 62, V30I_MODRM | 63, V30I_MODRM | 64, V30I_MODRM | 65, V30I_MODRM | 66, V30I_MODRM | 67, V30I_MODRM | 68,
	801, 802, 803, 804, 805, 806, 807, 808,
	809, 810, 811, 812, 813, 814, 815, 816,
	817, 226, V30I_HORS, V30I_HORS, 818, 819, V30I_MODRM | 69, V30I_MODRM | 70,
	900, 901, 902, 903, 904, 905, V30I_MODRM | 71, V30I_MODRM | 72,
};

static const uint16_t V30I_OPCODES_0F[256] = {
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	V30I_MODRM | 73, V30I_MODRM | 74, V30I_MODRM | 75, V30I_MODRM | 76, V30I_MODRM | 77, V30I_MODRM | 78, V30I_MODRM | 79, V30I_MODRM | 80,
	V30I_MODRM | 81, V30I_MODRM | 82, V30I_MODRM | 83, V30I_MODRM | 84, V30I_MODRM | 85, V30I_MODRM | 86, V30I_MODRM | 87, V30I_MODRM | 88,
	1033, 419, 1034, 419, 419, 419, 1035, 419,
	V30I_MODRM | 89, 419, V30I_MODRM | 90, 419, 419, 419, 419, 419,
	419, V30I_MODRM | 91, 419, V30I_MODRM | 92, 419, 419, 419, 419,
	419, V30I_MODRM | 93, 419, V30I_MODRM | 94, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	1066, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 419,
	1066, 419, 419, 419, 419, 419, 419, 419,
	419, 419, 419, 419, 419, 419, 419, 1067,
};

static const uint16_t V30I_SELON_MODRM[95][256] = {
	{
		3, 3, 3, 3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 4, 3,
		3, 3, 3, 3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 4, 3,
		3, 3, 3, 3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 4, 3,
		3, 3, 3, 3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 4, 3,
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	},
	{
		8, 8, 8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 8, 8, 9, 8,
		8, 8, 8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 8, 8, 9, 8,
		8, 8, 8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 8, 8, 9, 8,
		8, 8, 8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 8, 8, 9, 8,
		7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
		6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
		6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
		6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
		6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
		5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
		5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
		5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
		5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
	},
	{
		13, 13, 13, 13, 13, 13, 14, 13, 13, 13, 13, 13, 13, 13, 14, 13,
		13, 13, 13, 13, 13, 13, 14, 13, 13, 13, 13, 13, 13, 13, 14, 13,
		13, 13, 13, 13, 13, 13, 14, 13, 13, 13, 13, 13, 13, 13, 14, 13,
		13, 13, 13, 13, 13, 13, 14, 13, 13, 13, 13, 13, 13, 13, 14, 13,
		12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
		12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
		12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
		12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
		11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
		11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
		11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
		11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
		10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
		10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
		10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
		10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
	},
	{
		18, 18, 18, 18, 18, 18, 19, 18, 18, 18, 18, 18, 18, 18, 19, 18,
		18, 18, 18, 18, 18, 18, 19, 18, 18, 18, 18, 18, 18, 18, 19, 18,
		18, 18, 18, 18, 18, 18, 19, 18, 18, 18, 18, 18, 18, 18, 19, 18,
		18, 18, 18, 18, 18, 18, 19, 18, 18, 18, 18, 18, 18, 18, 19, 18,
		17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
		17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
		17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
		17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
		16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
		16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
		16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
		16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
	},
	{
		27, 27, 27, 27, 27, 27, 28, 27, 27, 27, 27, 27, 27, 27, 28, 27,
		27, 27, 27, 27, 27, 27, 28, 27, 27, 27, 27, 27, 27, 27, 28, 27,
		27, 27, 27, 27, 27, 27, 28, 27, 27, 27, 27, 27, 27, 27, 28, 27,
		27, 27, 27, 27, 27, 27, 28, 27, 27, 27, 27, 27, 27, 27, 28, 27,
		26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26,
		26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26,
		26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26,
		26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26,
		25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25,
		25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25,
		25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25,
		25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25,
		24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
		24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
		24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
		24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
	},
	{
		32, 32, 32, 32, 32, 32, 33, 32, 32, 32, 32, 32, 32, 32, 33, 32,
		32, 32, 32, 32, 32, 32, 33, 32, 32, 32, 32, 32, 32, 32, 33, 32,
		32, 32, 32, 32, 32, 32, 33, 32, 32, 32, 32, 32, 32, 32, 33, 32,
		32, 32, 32, 32, 32, 32, 33, 32, 32, 32, 32, 32, 32, 32, 33, 32,
		31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
		31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
		31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
		31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
		30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
		30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
		30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
		30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
		29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
		29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
		29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
		29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
	},
	{
		37, 37, 37, 37, 37, 37, 38, 37, 37, 37, 37, 37, 37, 37, 38, 37,
		37, 37, 37, 37, 37, 37, 38, 37, 37, 37, 37, 37, 37, 37, 38, 37,
		37, 37, 37, 37, 37, 37, 38, 37, 37, 37, 37, 37, 37, 37, 38, 37,
		37, 37, 37, 37, 37, 37, 38, 37, 37, 37, 37, 37, 37, 37, 38, 37,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35,
		35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35,
		35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35,
		35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35, 35,
		34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34,
		34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34,
		34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34,
		34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34,
	},
	{
		42, 42, 42, 42, 42, 42, 43, 42, 42, 42, 42, 42, 42, 42, 43, 42,
		42, 42, 42, 42, 42, 42, 43, 42, 42, 42, 42, 42, 42, 42, 43, 42,
		42, 42, 42, 42, 42, 42, 43, 42, 42, 42, 42, 42, 42, 42, 43, 42,
		42, 42, 42, 42, 42, 42, 43, 42, 42, 42, 42, 42, 42, 42, 43, 42,
		41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41,
		41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41,
		41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41,
		41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41,
		40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40,
		40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40,
		40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40,
		40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40,
		39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39,
		39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39,
		39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39,
		39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39, 39,
	},
	{
		50, 50, 50, 50, 50, 50, 51, 50, 50, 50, 50, 50, 50, 50, 51, 50,
		50, 50, 50, 50, 50, 50, 51, 50, 50, 50, 50, 50, 50, 50, 51, 50,
		50, 50, 50, 50, 50, 50, 51, 50, 50, 50, 50, 50, 50, 50, 51, 50,
		50, 50, 50, 50, 50, 50, 51, 50, 50, 50, 50, 50, 50, 50, 51, 50,
		49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
		49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
		49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
		49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
		47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
		47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
		47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
	},
	{
		55, 55, 55, 55, 55, 55, 56, 55, 55, 55, 55, 55, 55, 55, 56, 55,
		55, 55, 55, 55, 55, 55, 56, 55, 55, 55, 55, 55, 55, 55, 56, 55,
		55, 55, 55, 55, 55, 55, 56, 55, 55, 55, 55, 55, 55, 55, 56, 55,
		55, 55, 55, 55, 55, 55, 56, 55, 55, 55, 55, 55, 55, 55, 56, 55,
		54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54,
		54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54,
		54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54,
		54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54,
		53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53,
		53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53,
		53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53,
		53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53,
		52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52,
		52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52,
		52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52,
		52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52,
	},
	{
		60, 60, 60, 60, 60, 60, 61, 60, 60, 60, 60, 60, 60, 60, 61, 60,
		60, 60, 60, 60, 60, 60, 61, 60, 60, 60, 60, 60, 60, 60, 61, 60,
		60, 60, 60, 60, 60, 60, 61, 60, 60, 60, 60, 60, 60, 60, 61, 60,
		60, 60, 60, 60, 60, 60, 61, 60, 60, 60, 60, 60, 60, 60, 61, 60,
		59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59,
		59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59,
		59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59,
		59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59,
		58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58,
		58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58,
		58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58,
		58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58,
		57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57,
		57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57,
		57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57,
		57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57,
	},
	{
		65, 65, 65, 65, 65, 65, 66, 65, 65, 65, 65, 65, 65, 65, 66, 65,
		65, 65, 65, 65, 65, 65, 66, 65, 65, 65, 65, 65, 65, 65, 66, 65,
		65, 65, 65, 65, 65, 65, 66, 65, 65, 65, 65, 65, 65, 65, 66, 65,
		65, 65, 65, 65, 65, 65, 66, 65, 65, 65, 65, 65, 65, 65, 66, 65,
		64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
		64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
		64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
		64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
		63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
		63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
		63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
		63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
		62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62,
		62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62,
		62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62,
		62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62, 62,
	},
	{
		74, 74, 74, 74, 74, 74, 75, 74, 74, 74, 74, 74, 74, 74, 75, 74,
		74, 74, 74, 74, 74, 74, 75, 74, 74, 74, 74, 74, 74, 74, 75, 74,
		74, 74, 74, 74, 74, 74, 75, 74, 74, 74, 74, 74, 74, 74, 75, 74,
		74, 74, 74, 74, 74, 74, 75, 74, 74, 74, 74, 74, 74, 74, 75, 74,
		73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73,
		73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73,
		73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73,
		73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73,
		72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72,
		72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72,
		72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72,
		72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72,
		71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71,
		71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71,
		71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71,
		71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71,
	},
	{
		79, 79, 79, 79, 79, 79, 80, 79, 79, 79, 79, 79, 79, 79, 80, 79,
		79, 79, 79, 79, 79, 79, 80, 79, 79, 79, 79, 79, 79, 79, 80, 79,
		79, 79, 79, 79, 79, 79, 80, 79, 79, 79, 79, 79, 79, 79, 80, 79,
		79, 79, 79, 79, 79, 79, 80, 79, 79, 79, 79, 79, 79, 79, 80, 79,
		78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78,
		78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78,
		78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78,
		78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78, 78,
		77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
		77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
		77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
		77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
		76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76,
		76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76,
		76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76,
		76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76, 76,
	},
	{
		84, 84, 84, 84, 84, 84, 85, 84, 84, 84, 84, 84, 84, 84, 85, 84,
		84, 84, 84, 84, 84, 84, 85, 84, 84, 84, 84, 84, 84, 84, 85, 84,
		84, 84, 84, 84, 84, 84, 85, 84, 84, 84, 84, 84, 84, 84, 85, 84,
		84, 84, 84, 84, 84, 84, 85, 84, 84, 84, 84, 84, 84, 84, 85, 84,
		83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83,
		83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83,
		83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83,
		83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83, 83,
		82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82,
		82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82,
		82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82,
		82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82, 82,
		81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81,
		81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81,
		81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81,
		81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81,
	},
	{
		89, 89, 89, 89, 89, 89, 90, 89, 89, 89, 89, 89, 89, 89, 90, 89,
		89, 89, 89, 89, 89, 89, 90, 89, 89, 89, 89, 89, 89, 89, 90, 89,
		89, 89, 89, 89, 89, 89, 90, 89, 89, 89, 89, 89, 89, 89, 90, 89,
		89, 89, 89, 89, 89, 89, 90, 89, 89, 89, 89, 89, 89, 89, 90, 89,
		88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88,
		88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88,
		88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88,
		88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88, 88,
		87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87,
		87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87,
		87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87,
		87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87, 87,
		86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86,
		86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86,
		86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86,
		86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86, 86,
	},
	{
		98, 98, 98, 98, 98, 98, 99, 98, 98, 98, 98, 98, 98, 98, 99, 98,
		98, 98, 98, 98, 98, 98, 99, 98, 98, 98, 98, 98, 98, 98, 99, 98,
		98, 98, 98, 98, 98, 98, 99, 98, 98, 98, 98, 98, 98, 98, 99, 98,
		98, 98, 98, 98, 98, 98, 99, 98, 98, 98, 98, 98, 98, 98, 99, 98,
		97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97,
		97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97,
		97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97,
		97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97,
		96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96,
		96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96,
		96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96,
		96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96,
		95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95,
		95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95,
		95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95,
		95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95, 95,
	},
	{
		103, 103, 103, 103, 103, 103, 104, 103, 103, 103, 103, 103, 103, 103, 104, 103,
		103, 103, 103, 103, 103, 103, 104, 103, 103, 103, 103, 103, 103, 103, 104, 103,
		103, 103, 103, 103, 103, 103, 104, 103, 103, 103, 103, 103, 103, 103, 104, 103,
		103, 103, 103, 103, 103, 103, 104, 103, 103, 103, 103, 103, 103, 103, 104, 103,
		102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102,
		102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102,
		102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102,
		102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102,
		101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101,
		101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101,
		101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101,
		101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101,
		100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
		100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
		100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
		100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
	},
	{
		108, 108, 108, 108, 108, 108, 109, 108, 108, 108, 108, 108, 108, 108, 109, 108,
		108, 108, 108, 108, 108, 108, 109, 108, 108, 108, 108, 108, 108, 108, 109, 108,
		108, 108, 108, 108, 108, 108, 109, 108, 108, 108, 108, 108, 108, 108, 109, 108,
		108, 108, 108, 108, 108, 108, 109, 108, 108, 108, 108, 108, 108, 108, 109, 108,
		107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107,
		107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107,
		107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107,
		107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107, 107,
		106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106,
		106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106,
		106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106,
		106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106, 106,
		105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105,
		105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105,
		105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105,
		105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105, 105,
	},
	{
		113, 113, 113, 113, 113, 113, 114, 113, 113, 113, 113, 113, 113, 113, 114, 113,
		113, 113, 113, 113, 113, 113, 114, 113, 113, 113, 113, 113, 113, 113, 114, 113,
		113, 113, 113, 113, 113, 113, 114, 113, 113, 113, 113, 113, 113, 113, 114, 113,
		113, 113, 113, 113, 113, 113, 114, 113, 113, 113, 113, 113, 113, 113, 114, 113,
		112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112,
		112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112,
		112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112,
		112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112, 112,
		111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111,
		111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111,
		111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111,
		111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111, 111,
		110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110,
		110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110,
		110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110,
		110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110, 110,
	},
	{
		121, 121, 121, 121, 121, 121, 122, 121, 121, 121, 121, 121, 121, 121, 122, 121,
		121, 121, 121, 121, 121, 121, 122, 121, 121, 121, 121, 121, 121, 121, 122, 121,
		121, 121, 121, 121, 121, 121, 122, 121, 121, 121, 121, 121, 121, 121, 122, 121,
		121, 121, 121, 121, 121, 121, 122, 121, 121, 121, 121, 121, 121, 121, 122, 121,
		120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120,
		120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120,
		120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120,
		120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120, 120,
		119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
		119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
		119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
		119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
		118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118,
		118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118,
		118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118,
		118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118, 118,
	},
	{
		126, 126, 126, 126, 126, 126, 127, 126, 126, 126, 126, 126, 126, 126, 127, 126,
		126, 126, 126, 126, 126, 126, 127, 126, 126, 126, 126, 126, 126, 126, 127, 126,
		126, 126, 126, 126, 126, 126, 127, 126, 126, 126, 126, 126, 126, 126, 127, 126,
		126, 126, 126, 126, 126, 126, 127, 126, 126, 126, 126, 126, 126, 126, 127, 126,
		125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
		125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
		125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
		125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
		124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124,
		124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124,
		124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124,
		124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124, 124,
		123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123,
		123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123,
		123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123,
		123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123,
	},
	{
		131, 131, 131, 131, 131, 131, 132, 131, 131, 131, 131, 131, 131, 131, 132, 131,
		131, 131, 131, 131, 131, 131, 132, 131, 131, 131, 131, 131, 131, 131, 132, 131,
		131, 131, 131, 131, 131, 131, 132, 131, 131, 131, 131, 131, 131, 131, 132, 131,
		131, 131, 131, 131, 131, 131, 132, 131, 131, 131, 131, 131, 131, 131, 132, 131,
		130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
		130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
		130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
		130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
		129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129,
		129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129,
		129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129,
		129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129,
		128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
		128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
		128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
		128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
	},
	{
		136, 136, 136, 136, 136, 136, 137, 136, 136, 136, 136, 136, 136, 136, 137, 136,
		136, 136, 136, 136, 136, 136, 137, 136, 136, 136, 136, 136, 136, 136, 137, 136,
		136, 136, 136, 136, 136, 136, 137, 136, 136, 136, 136, 136, 136, 136, 137, 136,
		136, 136, 136, 136, 136, 136, 137, 136, 136, 136, 136, 136, 136, 136, 137, 136,
		135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135,
		135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135,
		135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135,
		135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135, 135,
		134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134,
		134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134,
		134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134,
		134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134, 134,
		133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133,
		133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133,
		133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133,
		133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133, 133,
	},
	{
		144, 144, 144, 144, 144, 144, 145, 144, 144, 144, 144, 144, 144, 144, 145, 144,
		144, 144, 144, 144, 144, 144, 145, 144, 144, 144, 144, 144, 144, 144, 145, 144,
		144, 144, 144, 144, 144, 144, 145, 144, 144, 144, 144, 144, 144, 144, 145, 144,
		144, 144, 144, 144, 144, 144, 145, 144, 144, 144, 144, 144, 144, 144, 145, 144,
		143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143,
		143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143,
		143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143,
		143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143, 143,
		142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142,
		142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142,
		142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142,
		142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142,
		141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
		141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
		141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
		141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
	},
	{
		149, 149, 149, 149, 149, 149, 150, 149, 149, 149, 149, 149, 149, 149, 150, 149,
		149, 149, 149, 149, 149, 149, 150, 149, 149, 149, 149, 149, 149, 149, 150, 149,
		149, 149, 149, 149, 149, 149, 150, 149, 149, 149, 149, 149, 149, 149, 150, 149,
		149, 149, 149, 149, 149, 149, 150, 149, 149, 149, 149, 149, 149, 149, 150, 149,
		148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148,
		148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148,
		148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148,
		148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148, 148,
		147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
		147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
		147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
		147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
		146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
		146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
		146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
		146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
	},
	{
		154, 154, 154, 154, 154, 154, 155, 154, 154, 154, 154, 154, 154, 154, 155, 154,
		154, 154, 154, 154, 154, 154, 155, 154, 154, 154, 154, 154, 154, 154, 155, 154,
		154, 154, 154, 154, 154, 154, 155, 154, 154, 154, 154, 154, 154, 154, 155, 154,
		154, 154, 154, 154, 154, 154, 155, 154, 154, 154, 154, 154, 154, 154, 155, 154,
		153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153,
		153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153,
		153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153,
		153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153,
		152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152,
		152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152,
		152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152,
		152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152, 152,
		151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151,
		151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151,
		151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151,
		151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151, 151,
	},
	{
		159, 159, 159, 159, 159, 159, 160, 159, 159, 159, 159, 159, 159, 159, 160, 159,
		159, 159, 159, 159, 159, 159, 160, 159, 159, 159, 159, 159, 159, 159, 160, 159,
		159, 159, 159, 159, 159, 159, 160, 159, 159, 159, 159, 159, 159, 159, 160, 159,
		159, 159, 159, 159, 159, 159, 160, 159, 159, 159, 159, 159, 159, 159, 160, 159,
		158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158,
		158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158,
		158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158,
		158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158, 158,
		157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157,
		157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157,
		157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157,
		157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157, 157,
		156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
		156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
		156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
		156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
	},
	{
		167, 167, 167, 167, 167, 167, 168, 167, 167, 167, 167, 167, 167, 167, 168, 167,
		167, 167, 167, 167, 167, 167, 168, 167, 167, 167, 167, 167, 167, 167, 168, 167,
		167, 167, 167, 167, 167, 167, 168, 167, 167, 167, 167, 167, 167, 167, 168, 167,
		167, 167, 167, 167, 167, 167, 168, 167, 167, 167, 167, 167, 167, 167, 168, 167,
		166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166,
		166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166,
		166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166,
		166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166,
		165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165,
		165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165,
		165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165,
		165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165, 165,
		164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164,
		164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164,
		164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164,
		164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164, 164,
	},
	{
		172, 172, 172, 172, 172, 172, 173, 172, 172, 172, 172, 172, 172, 172, 173, 172,
		172, 172, 172, 172, 172, 172, 173, 172, 172, 172, 172, 172, 172, 172, 173, 172,
		172, 172, 172, 172, 172, 172, 173, 172, 172, 172, 172, 172, 172, 172, 173, 172,
		172, 172, 172, 172, 172, 172, 173, 172, 172, 172, 172, 172, 172, 172, 173, 172,
		171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171,
		171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171,
		171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171,
		171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171,
		170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170,
		170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170,
		170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170,
		170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170, 170,
		169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169,
		169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169,
		169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169,
		169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169, 169,
	},
	{
		177, 177, 177, 177, 177, 177, 178, 177, 177, 177, 177, 177, 177, 177, 178, 177,
		177, 177, 177, 177, 177, 177, 178, 177, 177, 177, 177, 177, 177, 177, 178, 177,
		177, 177, 177, 177, 177, 177, 178, 177, 177, 177, 177, 177, 177, 177, 178, 177,
		177, 177, 177, 177, 177, 177, 178, 177, 177, 177, 177, 177, 177, 177, 178, 177,
		176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176,
		176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176,
		176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176,
		176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176, 176,
		175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175,
		175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175,
		175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175,
		175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175, 175,
		174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174,
		174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174,
		174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174,
		174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174, 174,
	},
	{
		182, 182, 182, 182, 182, 182, 183, 182, 182, 182, 182, 182, 182, 182, 183, 182,
		182, 182, 182, 182, 182, 182, 183, 182, 182, 182, 182, 182, 182, 182, 183, 182,
		182, 182, 182, 182, 182, 182, 183, 182, 182, 182, 182, 182, 182, 182, 183, 182,
		182, 182, 182, 182, 182, 182, 183, 182, 182, 182, 182, 182, 182, 182, 183, 182,
		181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181,
		181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181,
		181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181,
		181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181, 181,
		180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,
		180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,
		180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,
		180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,
		179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179,
		179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179,
		179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179,
		179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179,
	},
	{
		224, 224, 224, 224, 224, 224, 225, 224, 224, 224, 224, 224, 224, 224, 225, 224,
		224, 224, 224, 224, 224, 224, 225, 224, 224, 224, 224, 224, 224, 224, 225, 224,
		224, 224, 224, 224, 224, 224, 225, 224, 224, 224, 224, 224, 224, 224, 225, 224,
		224, 224, 224, 224, 224, 224, 225, 224, 224, 224, 224, 224, 224, 224, 225, 224,
		223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223,
		223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223,
		223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223,
		223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223, 223,
		222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222,
		222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222,
		222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222,
		222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222, 222,
		221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221,
		221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221,
		221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221,
		221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221, 221,
	},
	{
		231, 231, 231, 231, 231, 231, 232, 231, 231, 231, 231, 231, 231, 231, 232, 231,
		231, 231, 231, 231, 231, 231, 232, 231, 231, 231, 231, 231, 231, 231, 232, 231,
		231, 231, 231, 231, 231, 231, 232, 231, 231, 231, 231, 231, 231, 231, 232, 231,
		231, 231, 231, 231, 231, 231, 232, 231, 231, 231, 231, 231, 231, 231, 232, 231,
		230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230,
		230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230,
		230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230,
		230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230,
		229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229,
		229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229,
		229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229,
		229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229, 229,
		228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228,
		228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228,
		228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228,
		228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228, 228,
	},
	{
		237, 237, 237, 237, 237, 237, 238, 237, 237, 237, 237, 237, 237, 237, 238, 237,
		237, 237, 237, 237, 237, 237, 238, 237, 237, 237, 237, 237, 237, 237, 238, 237,
		237, 237, 237, 237, 237, 237, 238, 237, 237, 237, 237, 237, 237, 237, 238, 237,
		237, 237, 237, 237, 237, 237, 238, 237, 237, 237, 237, 237, 237, 237, 238, 237,
		236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236,
		236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236,
		236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236,
		236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236, 236,
		235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235,
		235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235,
		235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235,
		235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235, 235,
		234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234,
		234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234,
		234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234,
		234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 234,
	},
	{
		297, 297, 297, 297, 297, 297, 298, 297, 295, 295, 295, 295, 295, 295, 296, 295,
		293, 293, 293, 293, 293, 293, 294, 293, 291, 291, 291, 291, 291, 291, 292, 291,
		289, 289, 289, 289, 289, 289, 290, 289, 287, 287, 287, 287, 287, 287, 288, 287,
		285, 285, 285, 285, 285, 285, 286, 285, 283, 283, 283, 283, 283, 283, 284, 283,
		282, 282, 282, 282, 282, 282, 282, 282, 281, 281, 281, 281, 281, 281, 281, 281,
		280, 280, 280, 280, 280, 280, 280, 280, 279, 279, 279, 279, 279, 279, 279, 279,
		278, 278, 278, 278, 278, 278, 278, 278, 277, 277, 277, 277, 277, 277, 277, 277,
		276, 276, 276, 276, 276, 276, 276, 276, 275, 275, 275, 275, 275, 275, 275, 275,
		274, 274, 274, 274, 274, 274, 274, 274, 273, 273, 273, 273, 273, 273, 273, 273,
		272, 272, 272, 272, 272, 272, 272, 272, 271, 271, 271, 271, 271, 271, 271, 271,
		270, 270, 270, 270, 270, 270, 270, 270, 269, 269, 269, 269, 269, 269, 269, 269,
		268, 268, 268, 268, 268, 268, 268, 268, 267, 267, 267, 267, 267, 267, 267, 267,
		266, 266, 266, 266, 266, 266, 266, 266, 265, 265, 265, 265, 265, 265, 265, 265,
		264, 264, 264, 264, 264, 264, 264, 264, 263, 263, 263, 263, 263, 263, 263, 263,
		262, 262, 262, 262, 262, 262, 262, 262, 261, 261, 261, 261, 261, 261, 261, 261,
		260, 260, 260, 260, 260, 260, 260, 260, 259, 259, 259, 259, 259, 259, 259, 259,
	},
	{
		337, 337, 337, 337, 337, 337, 338, 337, 335, 335, 335, 335, 335, 335, 336, 335,
		333, 333, 333, 333, 333, 333, 334, 333, 331, 331, 331, 331, 331, 331, 332, 331,
		329, 329, 329, 329, 329, 329, 330, 329, 327, 327, 327, 327, 327, 327, 328, 327,
		325, 325, 325, 325, 325, 325, 326, 325, 323, 323, 323, 323, 323, 323, 324, 323,
		322, 322, 322, 322, 322, 322, 322, 322, 321, 321, 321, 321, 321, 321, 321, 321,
		320, 320, 320, 320, 320, 320, 320, 320, 319, 319, 319, 319, 319, 319, 319, 319,
		318, 318, 318, 318, 318, 318, 318, 318, 317, 317, 317, 317, 317, 317, 317, 317,
		316, 316, 316, 316, 316, 316, 316, 316, 315, 315, 315, 315, 315, 315, 315, 315,
		314, 314, 314, 314, 314, 314, 314, 314, 313, 313, 313, 313, 313, 313, 313, 313,
		312, 312, 312, 312, 312, 312, 312, 312, 311, 311, 311, 311, 311, 311, 311, 311,
		310, 310, 310, 310, 310, 310, 310, 310, 309, 309, 309, 309, 309, 309, 309, 309,
		308, 308, 308, 308, 308, 308, 308, 308, 307, 307, 307, 307, 307, 307, 307, 307,
		306, 306, 306, 306, 306, 306, 306, 306, 305, 305, 305, 305, 305, 305, 305, 305,
		304, 304, 304, 304, 304, 304, 304, 304, 303, 303, 303, 303, 303, 303, 303, 303,
		302, 302, 302, 302, 302, 302, 302, 302, 301, 301, 301, 301, 301, 301, 301, 301,
		300, 300, 300, 300, 300, 300, 300, 300, 299, 299, 299, 299, 299, 299, 299, 299,
	},
	{
		297, 297, 297, 297, 297, 297, 298, 297, 295, 295, 295, 295, 295, 295, 296, 295,
		293, 293, 293, 293, 293, 293, 294, 293, 291, 291, 291, 291, 291, 291, 292, 291,
		289, 289, 289, 289, 289, 289, 290, 289, 287, 287, 287, 287, 287, 287, 288, 287,
		285, 285, 285, 285, 285, 285, 286, 285, 283, 283, 283, 283, 283, 283, 284, 283,
		282, 282, 282, 282, 282, 282, 282, 282, 281, 281, 281, 281, 281, 281, 281, 281,
		280, 280, 280, 280, 280, 280, 280, 280, 279, 279, 279, 279, 279, 279, 279, 279,
		278, 278, 278, 278, 278, 278, 278, 278, 277, 277, 277, 277, 277, 277, 277, 277,
		276, 276, 276, 276, 276, 276, 276, 276, 275, 275, 275, 275, 275, 275, 275, 275,
		274, 274, 274, 274, 274, 274, 274, 274, 273, 273, 273, 273, 273, 273, 273, 273,
		272, 272, 272, 272, 272, 272, 272, 272, 271, 271, 271, 271, 271, 271, 271, 271,
		270, 270, 270, 270, 270, 270, 270, 270, 269, 269, 269, 269, 269, 269, 269, 269,
		268, 268, 268, 268, 268, 268, 268, 268, 267, 267, 267, 267, 267, 267, 267, 267,
		266, 266, 266, 266, 266, 266, 266, 266, 265, 265, 265, 265, 265, 265, 265, 265,
		264, 264, 264, 264, 264, 264, 264, 264, 263, 263, 263, 263, 263, 263, 263, 263,
		262, 262, 262, 262, 262, 262, 262, 262, 261, 261, 261, 261, 261, 261, 261, 261,
		260, 260, 260, 260, 260, 260, 260, 260, 259, 259, 259, 259, 259, 259, 259, 259,
	},
	{
		377, 377, 377, 377, 377, 377, 378, 377, 375, 375, 375, 375, 375, 375, 376, 375,
		373, 373, 373, 373, 373, 373, 374, 373, 371, 371, 371, 371, 371, 371, 372, 371,
		369, 369, 369, 369, 369, 369, 370, 369, 367, 367, 367, 367, 367, 367, 368, 367,
		365, 365, 365, 365, 365, 365, 366, 365, 363, 363, 363, 363, 363, 363, 364, 363,
		362, 362, 362, 362, 362, 362, 362, 362, 361, 361, 361, 361, 361, 361, 361, 361,
		360, 360, 360, 360, 360, 360, 360, 360, 359, 359, 359, 359, 359, 359, 359, 359,
		358, 358, 358, 358, 358, 358, 358, 358, 357, 357, 357, 357, 357, 357, 357, 357,
		356, 356, 356, 356, 356, 356, 356, 356, 355, 355, 355, 355, 355, 355, 355, 355,
		354, 354, 354, 354, 354, 354, 354, 354, 353, 353, 353, 353, 353, 353, 353, 353,
		352, 352, 352, 352, 352, 352, 352, 352, 351, 351, 351, 351, 351, 351, 351, 351,
		350, 350, 350, 350, 350, 350, 350, 350, 349, 349, 349, 349, 349, 349, 349, 349,
		348, 348, 348, 348, 348, 348, 348, 348, 347, 347, 347, 347, 347, 347, 347, 347,
		346, 346, 346, 346, 346, 346, 346, 346, 345, 345, 345, 345, 345, 345, 345, 345,
		344, 344, 344, 344, 344, 344, 344, 344, 343, 343, 343, 343, 343, 343, 343, 343,
		342, 342, 342, 342, 342, 342, 342, 342, 341, 341, 341, 341, 341, 341, 341, 341,
		340, 340, 340, 340, 340, 340, 340, 340, 339, 339, 339, 339, 339, 339, 339, 339,
	},
	{
		382, 382, 382, 382, 382, 382, 383, 382, 382, 382, 382, 382, 382, 382, 383, 382,
		382, 382, 382, 382, 382, 382, 383, 382, 382, 382, 382, 382, 382, 382, 383, 382,
		382, 382, 382, 382, 382, 382, 383, 382, 382, 382, 382, 382, 382, 382, 383, 382,
		382, 382, 382, 382, 382, 382, 383, 382, 382, 382, 382, 382, 382, 382, 383, 382,
		381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381,
		381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381,
		381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381,
		381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381, 381,
		380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380,
		380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380,
		380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380,
		380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380, 380,
		379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379,
		379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379,
		379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379,
		379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379, 379,
	},
	{
		387, 387, 387, 387, 387, 387, 388, 387, 387, 387, 387, 387, 387, 387, 388, 387,
		387, 387, 387, 387, 387, 387, 388, 387, 387, 387, 387, 387, 387, 387, 388, 387,
		387, 387, 387, 387, 387, 387, 388, 387, 387, 387, 387, 387, 387, 387, 388, 387,
		387, 387, 387, 387, 387, 387, 388, 387, 387, 387, 387, 387, 387, 387, 388, 387,
		386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386,
		386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386,
		386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386,
		386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386, 386,
		385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385,
		385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385,
		385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385,
		385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385,
		384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384,
		384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384,
		384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384,
		384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384, 384,
	},
	{
		392, 392, 392, 392, 392, 392, 393, 392, 392, 392, 392, 392, 392, 392, 393, 392,
		392, 392, 392, 392, 392, 392, 393, 392, 392, 392, 392, 392, 392, 392, 393, 392,
		392, 392, 392, 392, 392, 392, 393, 392, 392, 392, 392, 392, 392, 392, 393, 392,
		392, 392, 392, 392, 392, 392, 393, 392, 392, 392, 392, 392, 392, 392, 393, 392,
		391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391,
		391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391,
		391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391,
		391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391, 391,
		390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390,
		390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390,
		390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390,
		390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390, 390,
		389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389,
		389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389,
		389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389,
		389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389, 389,
	},
	{
		397, 397, 397, 397, 397, 397, 398, 397, 397, 397, 397, 397, 397, 397, 398, 397,
		397, 397, 397, 397, 397, 397, 398, 397, 397, 397, 397, 397, 397, 397, 398, 397,
		397, 397, 397, 397, 397, 397, 398, 397, 397, 397, 397, 397, 397, 397, 398, 397,
		397, 397, 397, 397, 397, 397, 398, 397, 397, 397, 397, 397, 397, 397, 398, 397,
		396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396,
		396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396,
		396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396,
		396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396, 396,
		395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395,
		395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395,
		395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395,
		395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395, 395,
		394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394,
		394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394,
		394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394,
		394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394, 394,
	},
	{
		402, 402, 402, 402, 402, 402, 403, 402, 402, 402, 402, 402, 402, 402, 403, 402,
		402, 402, 402, 402, 402, 402, 403, 402, 402, 402, 402, 402, 402, 402, 403, 402,
		402, 402, 402, 402, 402, 402, 403, 402, 402, 402, 402, 402, 402, 402, 403, 402,
		402, 402, 402, 402, 402, 402, 403, 402, 402, 402, 402, 402, 402, 402, 403, 402,
		401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401,
		401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401,
		401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401,
		401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401, 401,
		400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400,
		400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400,
		400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400,
		400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400, 400,
		399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399,
		399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399,
		399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399,
		399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399, 399,
	},
	{
		407, 407, 407, 407, 407, 407, 408, 407, 407, 407, 407, 407, 407, 407, 408, 407,
		407, 407, 407, 407, 407, 407, 408, 407, 407, 407, 407, 407, 407, 407, 408, 407,
		407, 407, 407, 407, 407, 407, 408, 407, 407, 407, 407, 407, 407, 407, 408, 407,
		407, 407, 407, 407, 407, 407, 408, 407, 407, 407, 407, 407, 407, 407, 408, 407,
		406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406,
		406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406,
		406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406,
		406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406, 406,
		405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405,
		405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405,
		405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405,
		405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405,
		404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404,
		404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404,
		404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404,
		404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404,
	},
	{
		412, 412, 412, 412, 412, 412, 413, 412, 412, 412, 412, 412, 412, 412, 413, 412,
		412, 412, 412, 412, 412, 412, 413, 412, 412, 412, 412, 412, 412, 412, 413, 412,
		412, 412, 412, 412, 412, 412, 413, 412, 412, 412, 412, 412, 412, 412, 413, 412,
		412, 412, 412, 412, 412, 412, 413, 412, 412, 412, 412, 412, 412, 412, 413, 412,
		411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411,
		411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411,
		411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411,
		411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411, 411,
		410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410,
		410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410,
		410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410,
		410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410, 410,
		409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409,
		409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409,
		409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409,
		409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409, 409,
	},
	{
		417, 417, 417, 417, 417, 417, 418, 417, 417, 417, 417, 417, 417, 417, 418, 417,
		417, 417, 417, 417, 417, 417, 418, 417, 417, 417, 417, 417, 417, 417, 418, 417,
		417, 417, 417, 417, 417, 417, 418, 417, 417, 417, 417, 417, 417, 417, 418, 417,
		417, 417, 417, 417, 417, 417, 418, 417, 417, 417, 417, 417, 417, 417, 418, 417,
		416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416,
		416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416,
		416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416,
		416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416, 416,
		415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415,
		415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415,
		415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415,
		415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415, 415,
		414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414,
		414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414,
		414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414,
		414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414, 414,
	},
	{
		438, 438, 438, 438, 438, 438, 439, 438, 436, 436, 436, 436, 436, 436, 437, 436,
		434, 434, 434, 434, 434, 434, 435, 434, 432, 432, 432, 432, 432, 432, 433, 432,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		431, 431, 431, 431, 431, 431, 431, 431, 430, 430, 430, 430, 430, 430, 430, 430,
		429, 429, 429, 429, 429, 429, 429, 429, 428, 428, 428, 428, 428, 428, 428, 428,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		427, 427, 427, 427, 427, 427, 427, 427, 426, 426, 426, 426, 426, 426, 426, 426,
		425, 425, 425, 425, 425, 425, 425, 425, 424, 424, 424, 424, 424, 424, 424, 424,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		423, 423, 423, 423, 423, 423, 423, 423, 422, 422, 422, 422, 422, 422, 422, 422,
		421, 421, 421, 421, 421, 421, 421, 421, 420, 420, 420, 420, 420, 420, 420, 420,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
		419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419, 419,
	},
	{
		443, 443, 443, 443, 443, 443, 444, 443, 443, 443, 443, 443, 443, 443, 444, 443,
		443, 443, 443, 443, 443, 443, 444, 443, 443, 443, 443, 443, 443, 443, 444, 443,
		443, 443, 443, 443, 443, 443, 444, 443, 443, 443, 443, 443, 443, 443, 444, 443,
		443, 443, 443, 443, 443, 443, 444, 443, 443, 443, 443, 443, 443, 443, 444, 443,
		442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442,
		442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442,
		442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442,
		442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442, 442,
		441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441,
		441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441,
		441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441,
		441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441, 441,
		440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440,
		440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440,
		440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440,
		440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440, 440,
	},
	{
		464, 464, 464, 464, 464, 464, 469, 464, 463, 463, 463, 463, 463, 463, 468, 463,
		462, 462, 462, 462, 462, 462, 467, 462, 461, 461, 461, 461, 461, 461, 466, 461,
		460, 460, 460, 460, 460, 460, 465, 460, 460, 460, 460, 460, 460, 460, 465, 460,
		460, 460, 460, 460, 460, 460, 465, 460, 460, 460, 460, 460, 460, 460, 465, 460,
		459, 459, 459, 459, 459, 459, 459, 459, 458, 458, 458, 458, 458, 458, 458, 458,
		457, 457, 457, 457, 457, 457, 457, 457, 456, 456, 456, 456, 456, 456, 456, 456,
		455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455,
		455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455, 455,
		454, 454, 454, 454, 454, 454, 454, 454, 453, 453, 453, 453, 453, 453, 453, 453,
		452, 452, 452, 452, 452, 452, 452, 452, 451, 451, 451, 451, 451, 451, 451, 451,
		450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450,
		450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450, 450,
		449, 449, 449, 449, 449, 449, 449, 449, 448, 448, 448, 448, 448, 448, 448, 448,
		447, 447, 447, 447, 447, 447, 447, 447, 446, 446, 446, 446, 446, 446, 446, 446,
		445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445,
		445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445, 445,
	},
	{
		473, 473, 473, 473, 473, 473, 474, 473, 473, 473, 473, 473, 473, 473, 474, 473,
		473, 473, 473, 473, 473, 473, 474, 473, 473, 473, 473, 473, 473, 473, 474, 473,
		473, 473, 473, 473, 473, 473, 474, 473, 473, 473, 473, 473, 473, 473, 474, 473,
		473, 473, 473, 473, 473, 473, 474, 473, 473, 473, 473, 473, 473, 473, 474, 473,
		472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472,
		472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472,
		472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472,
		472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472, 472,
		471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471,
		471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471,
		471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471,
		471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471, 471,
		470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470,
		470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470,
		470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470,
		470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470, 470,
	},
	{
		554, 554, 554, 554, 554, 554, 562, 554, 553, 553, 553, 553, 553, 553, 561, 553,
		552, 552, 552, 552, 552, 552, 560, 552, 551, 551, 551, 551, 551, 551, 559, 551,
		550, 550, 550, 550, 550, 550, 558, 550, 549, 549, 549, 549, 549, 549, 557, 549,
		548, 548, 548, 548, 548, 548, 556, 548, 547, 547, 547, 547, 547, 547, 555, 547,
		546, 546, 546, 546, 546, 546, 546, 546, 545, 545, 545, 545, 545, 545, 545, 545,
		544, 544, 544, 544, 544, 544, 544, 544, 543, 543, 543, 543, 543, 543, 543, 543,
		542, 542, 542, 542, 542, 542, 542, 542, 541, 541, 541, 541, 541, 541, 541, 541,
		540, 540, 540, 540, 540, 540, 540, 540, 539, 539, 539, 539, 539, 539, 539, 539,
		538, 538, 538, 538, 538, 538, 538, 538, 537, 537, 537, 537, 537, 537, 537, 537,
		536, 536, 536, 536, 536, 536, 536, 536, 535, 535, 535, 535, 535, 535, 535, 535,
		534, 534, 534, 534, 534, 534, 534, 534, 533, 533, 533, 533, 533, 533, 533, 533,
		532, 532, 532, 532, 532, 532, 532, 532, 531, 531, 531, 531, 531, 531, 531, 531,
		530, 530, 530, 530, 530, 530, 530, 530, 529, 529, 529, 529, 529, 529, 529, 529,
		528, 528, 528, 528, 528, 528, 528, 528, 527, 527, 527, 527, 527, 527, 527, 527,
		526, 526, 526, 526, 526, 526, 526, 526, 525, 525, 525, 525, 525, 525, 525, 525,
		524, 524, 524, 524, 524, 524, 524, 524, 523, 523, 523, 523, 523, 523, 523, 523,
	},
	{
		594, 594, 594, 594, 594, 594, 602, 594, 593, 593, 593, 593, 593, 593, 601, 593,
		592, 592, 592, 592, 592, 592, 600, 592, 591, 591, 591, 591, 591, 591, 599, 591,
		590, 590, 590, 590, 590, 590, 598, 590, 589, 589, 589, 589, 589, 589, 597, 589,
		588, 588, 588, 588, 588, 588, 596, 588, 587, 587, 587, 587, 587, 587, 595, 587,
		586, 586, 586, 586, 586, 586, 586, 586, 585, 585, 585, 585, 585, 585, 585, 585,
		584, 584, 584, 584, 584, 584, 584, 584, 583, 583, 583, 583, 583, 583, 583, 583,
		582, 582, 582, 582, 582, 582, 582, 582, 581, 581, 581, 581, 581, 581, 581, 581,
		580, 580, 580, 580, 580, 580, 580, 580, 579, 579, 579, 579, 579, 579, 579, 579,
		578, 578, 578, 578, 578, 578, 578, 578, 577, 577, 577, 577, 577, 577, 577, 577,
		576, 576, 576, 576, 576, 576, 576, 576, 575, 575, 575, 575, 575, 575, 575, 575,
		574, 574, 574, 574, 574, 574, 574, 574, 573, 573, 573, 573, 573, 573, 573, 573,
		572, 572, 572, 572, 572, 572, 572, 572, 571, 571, 571, 571, 571, 571, 571, 571,
		570, 570, 570, 570, 570, 570, 570, 570, 569, 569, 569, 569, 569, 569, 569, 569,
		568, 568, 568, 568, 568, 568, 568, 568, 567, 567, 567, 567, 567, 567, 567, 567,
		566, 566, 566, 566, 566, 566, 566, 566, 565, 565, 565, 565, 565, 565, 565, 565,
		564, 564, 564, 564, 564, 564, 564, 564, 563, 563, 563, 563, 563, 563, 563, 563,
	},
	{
		608, 608, 608, 608, 608, 608, 609, 608, 608, 608, 608, 608, 608, 608, 609, 608,
		608, 608, 608, 608, 608, 608, 609, 608, 608, 608, 608, 608, 608, 608, 609, 608,
		608, 608, 608, 608, 608, 608, 609, 608, 608, 608, 608, 608, 608, 608, 609, 608,
		608, 608, 608, 608, 608, 608, 609, 608, 608, 608, 608, 608, 608, 608, 609, 608,
		607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607,
		607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607,
		607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607,
		607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607, 607,
		606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606,
		606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606,
		606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606,
		606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606, 606,
		605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605,
		605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605,
		605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605,
		605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605, 605,
	},
	{
		613, 613, 613, 613, 613, 613, 614, 613, 613, 613, 613, 613, 613, 613, 614, 613,
		613, 613, 613, 613, 613, 613, 614, 613, 613, 613, 613, 613, 613, 613, 614, 613,
		613, 613, 613, 613, 613, 613, 614, 613, 613, 613, 613, 613, 613, 613, 614, 613,
		613, 613, 613, 613, 613, 613, 614, 613, 613, 613, 613, 613, 613, 613, 614, 613,
		612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612,
		612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612,
		612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612,
		612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612, 612,
		611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611,
		611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611,
		611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611,
		611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611, 611,
		610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610,
		610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610,
		610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610,
		610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610, 610,
	},
	{
		618, 618, 618, 618, 618, 618, 619, 618, 618, 618, 618, 618, 618, 618, 619, 618,
		618, 618, 618, 618, 618, 618, 619, 618, 618, 618, 618, 618, 618, 618, 619, 618,
		618, 618, 618, 618, 618, 618, 619, 618, 618, 618, 618, 618, 618, 618, 619, 618,
		618, 618, 618, 618, 618, 618, 619, 618, 618, 618, 618, 618, 618, 618, 619, 618,
		617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617,
		617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617,
		617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617,
		617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617, 617,
		616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616,
		616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616,
		616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616,
		616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616, 616,
		615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615,
		615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615,
		615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615,
		615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615, 615,
	},
	{
		623, 623, 623, 623, 623, 623, 624, 623, 623, 623, 623, 623, 623, 623, 624, 623,
		623, 623, 623, 623, 623, 623, 624, 623, 623, 623, 623, 623, 623, 623, 624, 623,
		623, 623, 623, 623, 623, 623, 624, 623, 623, 623, 623, 623, 623, 623, 624, 623,
		623, 623, 623, 623, 623, 623, 624, 623, 623, 623, 623, 623, 623, 623, 624, 623,
		622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622,
		622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622,
		622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622,
		622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622, 622,
		621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621,
		621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621,
		621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621,
		621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621, 621,
		620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620,
		620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620,
		620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620,
		620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620, 620,
	},
	{
		663, 663, 663, 663, 663, 663, 671, 663, 662, 662, 662, 662, 662, 662, 670, 662,
		661, 661, 661, 661, 661, 661, 669, 661, 660, 660, 660, 660, 660, 660, 668, 660,
		659, 659, 659, 659, 659, 659, 667, 659, 658, 658, 658, 658, 658, 658, 666, 658,
		657, 657, 657, 657, 657, 657, 665, 657, 656, 656, 656, 656, 656, 656, 664, 656,
		655, 655, 655, 655, 655, 655, 655, 655, 654, 654, 654, 654, 654, 654, 654, 654,
		653, 653, 653, 653, 653, 653, 653, 653, 652, 652, 652, 652, 652, 652, 652, 652,
		651, 651, 651, 651, 651, 651, 651, 651, 650, 650, 650, 650, 650, 650, 650, 650,
		649, 649, 649, 649, 649, 649, 649, 649, 648, 648, 648, 648, 648, 648, 648, 648,
		647, 647, 647, 647, 647, 647, 647, 647, 646, 646, 646, 646, 646, 646, 646, 646,
		645, 645, 645, 645, 645, 645, 645, 645, 644, 644, 644, 644, 644, 644, 644, 644,
		643, 643, 643, 643, 643, 643, 643, 643, 642, 642, 642, 642, 642, 642, 642, 642,
		641, 641, 641, 641, 641, 641, 641, 641, 640, 640, 640, 640, 640, 640, 640, 640,
		639, 639, 639, 639, 639, 639, 639, 639, 638, 638, 638, 638, 638, 638, 638, 638,
		637, 637, 637, 637, 637, 637, 637, 637, 636, 636, 636, 636, 636, 636, 636, 636,
		635, 635, 635, 635, 635, 635, 635, 635, 634, 634, 634, 634, 634, 634, 634, 634,
		633, 633, 633, 633, 633, 633, 633, 633, 632, 632, 632, 632, 632, 632, 632, 632,
	},
	{
		703, 703, 703, 703, 703, 703, 711, 703, 702, 702, 702, 702, 702, 702, 710, 702,
		701, 701, 701, 701, 701, 701, 709, 701, 700, 700, 700, 700, 700, 700, 708, 700,
		699, 699, 699, 699, 699, 699, 707, 699, 698, 698, 698, 698, 698, 698, 706, 698,
		697, 697, 697, 697, 697, 697, 705, 697, 696, 696, 696, 696, 696, 696, 704, 696,
		695, 695, 695, 695, 695, 695, 695, 695, 694, 694, 694, 694, 694, 694, 694, 694,
		693, 693, 693, 693, 693, 693, 693, 693, 692, 692, 692, 692, 692, 692, 692, 692,
		691, 691, 691, 691, 691, 691, 691, 691, 690, 690, 690, 690, 690, 690, 690, 690,
		689, 689, 689, 689, 689, 689, 689, 689, 688, 688, 688, 688, 688, 688, 688, 688,
		687, 687, 687, 687, 687, 687, 687, 687, 686, 686, 686, 686, 686, 686, 686, 686,
		685, 685, 685, 685, 685, 685, 685, 685, 684, 684, 684, 684, 684, 684, 684, 684,
		683, 683, 683, 683, 683, 683, 683, 683, 682, 682, 682, 682, 682, 682, 682, 682,
		681, 681, 681, 681, 681, 681, 681, 681, 680, 680, 680, 680, 680, 680, 680, 680,
		679, 679, 679, 679, 679, 679, 679, 679, 678, 678, 678, 678, 678, 678, 678, 678,
		677, 677, 677, 677, 677, 677, 677, 677, 676, 676, 676, 676, 676, 676, 676, 676,
		675, 675, 675, 675, 675, 675, 675, 675, 674, 674, 674, 674, 674, 674, 674, 674,
		673, 673, 673, 673, 673, 673, 673, 673, 672, 672, 672, 672, 672, 672, 672, 672,
	},
	{
		743, 743, 743, 743, 743, 743, 751, 743, 742, 742, 742, 742, 742, 742, 750, 742,
		741, 741, 741, 741, 741, 741, 749, 741, 740, 740, 740, 740, 740, 740, 748, 740,
		739, 739, 739, 739, 739, 739, 747, 739, 738, 738, 738, 738, 738, 738, 746, 738,
		737, 737, 737, 737, 737, 737, 745, 737, 736, 736, 736, 736, 736, 736, 744, 736,
		735, 735, 735, 735, 735, 735, 735, 735, 734, 734, 734, 734, 734, 734, 734, 734,
		733, 733, 733, 733, 733, 733, 733, 733, 732, 732, 732, 732, 732, 732, 732, 732,
		731, 731, 731, 731, 731, 731, 731, 731, 730, 730, 730, 730, 730, 730, 730, 730,
		729, 729, 729, 729, 729, 729, 729, 729, 728, 728, 728, 728, 728, 728, 728, 728,
		727, 727, 727, 727, 727, 727, 727, 727, 726, 726, 726, 726, 726, 726, 726, 726,
		725, 725, 725, 725, 725, 725, 725, 725, 724, 724, 724, 724, 724, 724, 724, 724,
		723, 723, 723, 723, 723, 723, 723, 723, 722, 722, 722, 722, 722, 722, 722, 722,
		721, 721, 721, 721, 721, 721, 721, 721, 720, 720, 720, 720, 720, 720, 720, 720,
		719, 719, 719, 719, 719, 719, 719, 719, 718, 718, 718, 718, 718, 718, 718, 718,
		717, 717, 717, 717, 717, 717, 717, 717, 716, 716, 716, 716, 716, 716, 716, 716,
		715, 715, 715, 715, 715, 715, 715, 715, 714, 714, 714, 714, 714, 714, 714, 714,
		713, 713, 713, 713, 713, 713, 713, 713, 712, 712, 712, 712, 712, 712, 712, 712,
	},
	{
		783, 783, 783, 783, 783, 783, 791, 783, 782, 782, 782, 782, 782, 782, 790, 782,
		781, 781, 781, 781, 781, 781, 789, 781, 780, 780, 780, 780, 780, 780, 788, 780,
		779, 779, 779, 779, 779, 779, 787, 779, 778, 778, 778, 778, 778, 778, 786, 778,
		777, 777, 777, 777, 777, 777, 785, 777, 776, 776, 776, 776, 776, 776, 784, 776,
		775, 775, 775, 775, 775, 775, 775, 775, 774, 774, 774, 774, 774, 774, 774, 774,
		773, 773, 773, 773, 773, 773, 773, 773, 772, 772, 772, 772, 772, 772, 772, 772,
		771, 771, 771, 771, 771, 771, 771, 771, 770, 770, 770, 770, 770, 770, 770, 770,
		769, 769, 769, 769, 769, 769, 769, 769, 768, 768, 768, 768, 768, 768, 768, 768,
		767, 767, 767, 767, 767, 767, 767, 767, 766, 766, 766, 766, 766, 766, 766, 766,
		765, 765, 765, 765, 765, 765, 765, 765, 764, 764, 764, 764, 764, 764, 764, 764,
		763, 763, 763, 763, 763, 763, 763, 763, 762, 762, 762, 762, 762, 762, 762, 762,
		761, 761, 761, 761, 761, 761, 761, 761, 760, 760, 760, 760, 760, 760, 760, 760,
		759, 759, 759, 759, 759, 759, 759, 759, 758, 758, 758, 758, 758, 758, 758, 758,
		757, 757, 757, 757, 757, 757, 757, 757, 756, 756, 756, 756, 756, 756, 756, 756,
		755, 755, 755, 755, 755, 755, 755, 755, 754, 754, 754, 754, 754, 754, 754, 754,
		753, 753, 753, 753, 753, 753, 753, 753, 752, 752, 752, 752, 752, 752, 752, 752,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		799, 799, 799, 799, 799, 799, 800, 799, 799, 799, 799, 799, 799, 799, 800, 799,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798, 798,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797, 797,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
		796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796, 796,
	},
	{
		851, 851, 851, 851, 851, 851, 859, 851, 850, 850, 850, 850, 850, 850, 858, 850,
		849, 849, 849, 849, 849, 849, 857, 849, 848, 848, 848, 848, 848, 848, 856, 848,
		847, 847, 847, 847, 847, 847, 855, 847, 846, 846, 846, 846, 846, 846, 854, 846,
		845, 845, 845, 845, 845, 845, 853, 845, 844, 844, 844, 844, 844, 844, 852, 844,
		843, 843, 843, 843, 843, 843, 843, 843, 842, 842, 842, 842, 842, 842, 842, 842,
		841, 841, 841, 841, 841, 841, 841, 841, 840, 840, 840, 840, 840, 840, 840, 840,
		839, 839, 839, 839, 839, 839, 839, 839, 838, 838, 838, 838, 838, 838, 838, 838,
		837, 837, 837, 837, 837, 837, 837, 837, 836, 836, 836, 836, 836, 836, 836, 836,
		835, 835, 835, 835, 835, 835, 835, 835, 834, 834, 834, 834, 834, 834, 834, 834,
		833, 833, 833, 833, 833, 833, 833, 833, 832, 832, 832, 832, 832, 832, 832, 832,
		831, 831, 831, 831, 831, 831, 831, 831, 830, 830, 830, 830, 830, 830, 830, 830,
		829, 829, 829, 829, 829, 829, 829, 829, 828, 828, 828, 828, 828, 828, 828, 828,
		827, 827, 827, 827, 827, 827, 827, 827, 826, 826, 826, 826, 826, 826, 826, 826,
		825, 825, 825, 825, 825, 825, 825, 825, 824, 824, 824, 824, 824, 824, 824, 824,
		823, 823, 823, 823, 823, 823, 823, 823, 822, 822, 822, 822, 822, 822, 822, 822,
		821, 821, 821, 821, 821, 821, 821, 821, 820, 820, 820, 820, 820, 820, 820, 820,
	},
	{
		891, 891, 891, 891, 891, 891, 899, 891, 890, 890, 890, 890, 890, 890, 898, 890,
		889, 889, 889, 889, 889, 889, 897, 889, 888, 888, 888, 888, 888, 888, 896, 888,
		887, 887, 887, 887, 887, 887, 895, 887, 886, 886, 886, 886, 886, 886, 894, 886,
		885, 885, 885, 885, 885, 885, 893, 885, 884, 884, 884, 884, 884, 884, 892, 884,
		883, 883, 883, 883, 883, 883, 883, 883, 882, 882, 882, 882, 882, 882, 882, 882,
		881, 881, 881, 881, 881, 881, 881, 881, 880, 880, 880, 880, 880, 880, 880, 880,
		879, 879, 879, 879, 879, 879, 879, 879, 878, 878, 878, 878, 878, 878, 878, 878,
		877, 877, 877, 877, 877, 877, 877, 877, 876, 876, 876, 876, 876, 876, 876, 876,
		875, 875, 875, 875, 875, 875, 875, 875, 874, 874, 874, 874, 874, 874, 874, 874,
		873, 873, 873, 873, 873, 873, 873, 873, 872, 872, 872, 872, 872, 872, 872, 872,
		871, 871, 871, 871, 871, 871, 871, 871, 870, 870, 870, 870, 870, 870, 870, 870,
		869, 869, 869, 869, 869, 869, 869, 869, 868, 868, 868, 868, 868, 868, 868, 868,
		867, 867, 867, 867, 867, 867, 867, 867, 866, 866, 866, 866, 866, 866, 866, 866,
		865, 865, 865, 865, 865, 865, 865, 865, 864, 864, 864, 864, 864, 864, 864, 864,
		863, 863, 863, 863, 863, 863, 863, 863, 862, 862, 862, 862, 862, 862, 862, 862,
		861, 861, 861, 861, 861, 861, 861, 861, 860, 860, 860, 860, 860, 860, 860, 860,
	},
	{
		914, 914, 914, 914, 914, 914, 916, 914, 913, 913, 913, 913, 913, 913, 915, 913,
		850, 850, 850, 850, 850, 850, 858, 850, 850, 850, 850, 850, 850, 850, 858, 850,
		850, 850, 850, 850, 850, 850, 858, 850, 850, 850, 850, 850, 850, 850, 858, 850,
		850, 850, 850, 850, 850, 850, 858, 850, 850, 850, 850, 850, 850, 850, 858, 850,
		912, 912, 912, 912, 912, 912, 912, 912, 911, 911, 911, 911, 911, 911, 911, 911,
		842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842,
		842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842,
		842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842, 842,
		910, 910, 910, 910, 910, 910, 910, 910, 909, 909, 909, 909, 909, 909, 909, 909,
		834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834,
		834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834,
		834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834, 834,
		908, 908, 908, 908, 908, 908, 908, 908, 907, 907, 907, 907, 907, 907, 907, 907,
		906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906,
		906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906,
		906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906, 906,
	},
	{
		945, 945, 945, 945, 945, 945, 952, 945, 944, 944, 944, 944, 944, 944, 951, 944,
		943, 943, 943, 943, 943, 943, 950, 943, 942, 942, 942, 942, 942, 942, 949, 942,
		941, 941, 941, 941, 941, 941, 948, 941, 940, 940, 940, 940, 940, 940, 947, 940,
		939, 939, 939, 939, 939, 939, 946, 939, 890, 890, 890, 890, 890, 890, 898, 890,
		938, 938, 938, 938, 938, 938, 938, 938, 937, 937, 937, 937, 937, 937, 937, 937,
		936, 936, 936, 936, 936, 936, 936, 936, 935, 935, 935, 935, 935, 935, 935, 935,
		934, 934, 934, 934, 934, 934, 934, 934, 933, 933, 933, 933, 933, 933, 933, 933,
		932, 932, 932, 932, 932, 932, 932, 932, 882, 882, 882, 882, 882, 882, 882, 882,
		931, 931, 931, 931, 931, 931, 931, 931, 930, 930, 930, 930, 930, 930, 930, 930,
		929, 929, 929, 929, 929, 929, 929, 929, 928, 928, 928, 928, 928, 928, 928, 928,
		927, 927, 927, 927, 927, 927, 927, 927, 926, 926, 926, 926, 926, 926, 926, 926,
		925, 925, 925, 925, 925, 925, 925, 925, 874, 874, 874, 874, 874, 874, 874, 874,
		924, 924, 924, 924, 924, 924, 924, 924, 923, 923, 923, 923, 923, 923, 923, 923,
		922, 922, 922, 922, 922, 922, 922, 922, 921, 921, 921, 921, 921, 921, 921, 921,
		920, 920, 920, 920, 920, 920, 920, 920, 919, 919, 919, 919, 919, 919, 919, 919,
		918, 918, 918, 918, 918, 918, 918, 918, 917, 917, 917, 917, 917, 917, 917, 917,
	},
	{
		956, 956, 956, 956, 956, 956, 957, 956, 956, 956, 956, 956, 956, 956, 957, 956,
		956, 956, 956, 956, 956, 956, 957, 956, 956, 956, 956, 956, 956, 956, 957, 956,
		956, 956, 956, 956, 956, 956, 957, 956, 956, 956, 956, 956, 956, 956, 957, 956,
		956, 956, 956, 956, 956, 956, 957, 956, 956, 956, 956, 956, 956, 956, 957, 956,
		955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955,
		955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955,
		955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955,
		955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955, 955,
		954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954,
		954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954,
		954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954,
		954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954, 954,
		953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953,
		953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953,
		953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953,
		953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953, 953,
	},
	{
		961, 961, 961, 961, 961, 961, 962, 961, 961, 961, 961, 961, 961, 961, 962, 961,
		961, 961, 961, 961, 961, 961, 962, 961, 961, 961, 961, 961, 961, 961, 962, 961,
		961, 961, 961, 961, 961, 961, 962, 961, 961, 961, 961, 961, 961, 961, 962, 961,
		961, 961, 961, 961, 961, 961, 962, 961, 961, 961, 961, 961, 961, 961, 962, 961,
		960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960,
		960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960,
		960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960,
		960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960, 960,
		959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959,
		959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959,
		959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959,
		959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959, 959,
		958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958,
		958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958,
		958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958,
		958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958, 958,
	},
	{
		966, 966, 966, 966, 966, 966, 967, 966, 966, 966, 966, 966, 966, 966, 967, 966,
		966, 966, 966, 966, 966, 966, 967, 966, 966, 966, 966, 966, 966, 966, 967, 966,
		966, 966, 966, 966, 966, 966, 967, 966, 966, 966, 966, 966, 966, 966, 967, 966,
		966, 966, 966, 966, 966, 966, 967, 966, 966, 966, 966, 966, 966, 966, 967, 966,
		965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965,
		965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965,
		965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965,
		965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965, 965,
		964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964,
		964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964,
		964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964,
		964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964, 964,
		963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963,
		963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963,
		963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963,
		963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963, 963,
	},
	{
		971, 971, 971, 971, 971, 971, 972, 971, 971, 971, 971, 971, 971, 971, 972, 971,
		971, 971, 971, 971, 971, 971, 972, 971, 971, 971, 971, 971, 971, 971, 972, 971,
		971, 971, 971, 971, 971, 971, 972, 971, 971, 971, 971, 971, 971, 971, 972, 971,
		971, 971, 971, 971, 971, 971, 972, 971, 971, 971, 971, 971, 971, 971, 972, 971,
		970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
		970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
		970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
		970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
		969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969,
		969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969,
		969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969,
		969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969, 969,
		968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968,
		968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968,
		968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968,
		968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968, 968,
	},
	{
		976, 976, 976, 976, 976, 976, 977, 976, 976, 976, 976, 976, 976, 976, 977, 976,
		976, 976, 976, 976, 976, 976, 977, 976, 976, 976, 976, 976, 976, 976, 977, 976,
		976, 976, 976, 976, 976, 976, 977, 976, 976, 976, 976, 976, 976, 976, 977, 976,
		976, 976, 976, 976, 976, 976, 977, 976, 976, 976, 976, 976, 976, 976, 977, 976,
		975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975,
		975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975,
		975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975,
		975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975, 975,
		974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974,
		974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974,
		974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974,
		974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974, 974,
		973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973,
		973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973,
		973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973,
		973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973, 973,
	},
	{
		981, 981, 981, 981, 981, 981, 982, 981, 981, 981, 981, 981, 981, 981, 982, 981,
		981, 981, 981, 981, 981, 981, 982, 981, 981, 981, 981, 981, 981, 981, 982, 981,
		981, 981, 981, 981, 981, 981, 982, 981, 981, 981, 981, 981, 981, 981, 982, 981,
		981, 981, 981, 981, 981, 981, 982, 981, 981, 981, 981, 981, 981, 981, 982, 981,
		980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980,
		980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980,
		980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980,
		980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980, 980,
		979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979,
		979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979,
		979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979,
		979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979, 979,
		978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978,
		978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978,
		978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978,
		978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978, 978,
	},
	{
		986, 986, 986, 986, 986, 986, 987, 986, 986, 986, 986, 986, 986, 986, 987, 986,
		986, 986, 986, 986, 986, 986, 987, 986, 986, 986, 986, 986, 986, 986, 987, 986,
		986, 986, 986, 986, 986, 986, 987, 986, 986, 986, 986, 986, 986, 986, 987, 986,
		986, 986, 986, 986, 986, 986, 987, 986, 986, 986, 986, 986, 986, 986, 987, 986,
		985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985,
		985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985,
		985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985,
		985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985, 985,
		984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984,
		984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984,
		984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984,
		984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984, 984,
		983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983,
		983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983,
		983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983,
		983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983, 983,
	},
	{
		991, 991, 991, 991, 991, 991, 992, 991, 991, 991, 991, 991, 991, 991, 992, 991,
		991, 991, 991, 991, 991, 991, 992, 991, 991, 991, 991, 991, 991, 991, 992, 991,
		991, 991, 991, 991, 991, 991, 992, 991, 991, 991, 991, 991, 991, 991, 992, 991,
		991, 991, 991, 991, 991, 991, 992, 991, 991, 991, 991, 991, 991, 991, 992, 991,
		990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990,
		990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990,
		990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990,
		990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990, 990,
		989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989,
		989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989,
		989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989,
		989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989, 989,
		988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988,
		988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988,
		988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988,
		988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988, 988,
	},
	{
		996, 996, 996, 996, 996, 996, 997, 996, 996, 996, 996, 996, 996, 996, 997, 996,
		996, 996, 996, 996, 996, 996, 997, 996, 996, 996, 996, 996, 996, 996, 997, 996,
		996, 996, 996, 996, 996, 996, 997, 996, 996, 996, 996, 996, 996, 996, 997, 996,
		996, 996, 996, 996, 996, 996, 997, 996, 996, 996, 996, 996, 996, 996, 997, 996,
		995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995,
		995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995,
		995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995,
		995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995, 995,
		994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994,
		994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994,
		994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994,
		994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994, 994,
		993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993,
		993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993,
		993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993,
		993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993, 993,
	},
	{
		1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001,
		1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001,
		1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001,
		1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1002, 1001,
		1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
		1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
		1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
		1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
		999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999,
		999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999,
		999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999,
		999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999, 999,
		998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998,
		998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998,
		998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998,
		998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998, 998,
	},
	{
		1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006, 1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006,
		1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006, 1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006,
		1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006, 1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006,
		1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006, 1006, 1006, 1006, 1006, 1006, 1006, 1007, 1006,
		1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005,
		1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005,
		1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005,
		1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005, 1005,
		1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004,
		1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004,
		1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004,
		1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004, 1004,
		1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003,
		1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003,
		1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003,
		1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003, 1003,
	},
	{
		1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011, 1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011,
		1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011, 1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011,
		1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011, 1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011,
		1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011, 1011, 1011, 1011, 1011, 1011, 1011, 1012, 1011,
		1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010,
		1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010,
		1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010,
		1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010, 1010,
		1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009,
		1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009,
		1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009,
		1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009, 1009,
		1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008,
		1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008,
		1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008,
		1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008, 1008,
	},
	{
		1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016, 1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016,
		1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016, 1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016,
		1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016, 1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016,
		1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016, 1016, 1016, 1016, 1016, 1016, 1016, 1017, 1016,
		1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015,
		1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015,
		1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015,
		1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015, 1015,
		1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014,
		1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014,
		1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014,
		1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014, 1014,
		1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013,
		1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013,
		1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013,
		1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013, 1013,
	},
	{
		1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021, 1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021,
		1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021, 1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021,
		1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021, 1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021,
		1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021, 1021, 1021, 1021, 1021, 1021, 1021, 1022, 1021,
		1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020,
		1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020,
		1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020,
		1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020, 1020,
		1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019,
		1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019,
		1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019,
		1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019, 1019,
		1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018,
		1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018,
		1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018,
		1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018, 1018,
	},
	{
		1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026, 1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026,
		1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026, 1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026,
		1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026, 1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026,
		1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026, 1026, 1026, 1026, 1026, 1026, 1026, 1027, 1026,
		1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025,
		1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025,
		1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025,
		1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025, 1025,
		1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024,
		1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024,
		1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024,
		1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024,
		1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023,
		1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023,
		1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023,
		1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023,
	},
	{
		1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031, 1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031,
		1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031, 1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031,
		1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031, 1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031,
		1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031, 1031, 1031, 1031, 1031, 1031, 1031, 1032, 1031,
		1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030,
		1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030,
		1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030,
		1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030, 1030,
		1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029,
		1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029,
		1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029,
		1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029, 1029,
		1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028,
		1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028,
		1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028,
		1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028, 1028,
	},
	{
		1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039, 1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039,
		1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039, 1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039,
		1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039, 1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039,
		1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039, 1039, 1039, 1039, 1039, 1039, 1039, 1040, 1039,
		1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038,
		1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038,
		1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038,
		1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038, 1038,
		1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037,
		1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037,
		1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037,
		1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037, 1037,
		1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036,
		1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036,
		1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036,
		1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036, 1036,
	},
	{
		1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044, 1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044,
		1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044, 1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044,
		1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044, 1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044,
		1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044, 1044, 1044, 1044, 1044, 1044, 1044, 1045, 1044,
		1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043,
		1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043,
		1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043,
		1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043, 1043,
		1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042,
		1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042,
		1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042,
		1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042, 1042,
		1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041,
		1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041,
		1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041,
		1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041, 1041,
	},
	{
		1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049, 1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049,
		1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049, 1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049,
		1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049, 1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049,
		1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049, 1049, 1049, 1049, 1049, 1049, 1049, 1050, 1049,
		1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048,
		1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048,
		1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048,
		1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048, 1048,
		1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047,
		1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047,
		1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047,
		1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047, 1047,
		1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046,
		1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046,
		1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046,
		1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046, 1046,
	},
	{
		1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054, 1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054,
		1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054, 1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054,
		1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054, 1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054,
		1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054, 1054, 1054, 1054, 1054, 1054, 1054, 1055, 1054,
		1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053,
		1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053,
		1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053,
		1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053, 1053,
		1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052,
		1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052,
		1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052,
		1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052, 1052,
		1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051,
		1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051,
		1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051,
		1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051, 1051,
	},
	{
		1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059,
		1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059,
		1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059,
		1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1060, 1059,
		1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058,
		1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058,
		1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058,
		1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058, 1058,
		1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057,
		1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057,
		1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057,
		1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057, 1057,
		1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056,
		1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056,
		1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056,
		1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056, 1056,
	},
	{
		1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064, 1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064,
		1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064, 1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064,
		1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064, 1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064,
		1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064, 1064, 1064, 1064, 1064, 1064, 1064, 1065, 1064,
		1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063,
		1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063,
		1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063,
		1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063, 1063,
		1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062,
		1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062,
		1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062,
		1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062, 1062,
		1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061,
		1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061,
		1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061,
		1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061, 1061,
	},
};

/* les chaînes répétées (do_repnc, do_repc, do_repne, do_repe), comme les écrit le traducteur */
static /* repnc 6C : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_6C(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)V30_ENTREE8(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc 6D : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_6D(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)V30_ENTREE16(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc 6E : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_6E(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE8(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc 6F : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_6F(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE16(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc A4 : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_A4(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc A5 : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_A5(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0x10u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc A6 : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_A6(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc A7 : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_A7(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AA : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AA(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AB : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AB(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(v30.aw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s1_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s1_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AC : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AC(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | s1_value));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AD : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AD(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s2_cycles = ((((v30.ix) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s2_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AE : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AE(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = (uint32_t)(uint8_t)(v30.aw);
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repnc AF : do_repnc de MAME, un tour à la fois */
int v30i_rep_64_AF(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = v30.aw;
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s4_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s4_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.cy);
}

static /* repc 6C : do_repc de MAME, un tour à la fois */
int v30i_rep_65_6C(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)V30_ENTREE8(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc 6D : do_repc de MAME, un tour à la fois */
int v30i_rep_65_6D(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)V30_ENTREE16(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc 6E : do_repc de MAME, un tour à la fois */
int v30i_rep_65_6E(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE8(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc 6F : do_repc de MAME, un tour à la fois */
int v30i_rep_65_6F(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE16(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc A4 : do_repc de MAME, un tour à la fois */
int v30i_rep_65_A4(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc A5 : do_repc de MAME, un tour à la fois */
int v30i_rep_65_A5(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0x10u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc A6 : do_repc de MAME, un tour à la fois */
int v30i_rep_65_A6(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc A7 : do_repc de MAME, un tour à la fois */
int v30i_rep_65_A7(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AA : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AA(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AB : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AB(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(v30.aw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s1_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s1_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AC : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AC(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | s1_value));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AD : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AD(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s2_cycles = ((((v30.ix) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s2_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AE : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AE(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = (uint32_t)(uint8_t)(v30.aw);
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repc AF : do_repc de MAME, un tour à la fois */
int v30i_rep_65_AF(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = v30.aw;
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s4_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s4_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.cy) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.cy);
}

static /* repne 6C : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_6C(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)V30_ENTREE8(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne 6D : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_6D(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)V30_ENTREE16(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne 6E : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_6E(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE8(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne 6F : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_6F(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE16(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne A4 : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_A4(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne A5 : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_A5(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0x10u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne A6 : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_A6(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.z);
}

static /* repne A7 : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_A7(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.z);
}

static /* repne AA : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AA(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne AB : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AB(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(v30.aw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s1_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s1_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne AC : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AC(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | s1_value));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne AD : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AD(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s2_cycles = ((((v30.ix) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s2_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* repne AE : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AE(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = (uint32_t)(uint8_t)(v30.aw);
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.z);
}

static /* repne AF : do_repne de MAME, un tour à la fois */
int v30i_rep_F2_AF(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = v30.aw;
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s4_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s4_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (!v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (!v30.z);
}

static /* rep 6C : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_6C(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)V30_ENTREE8(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep 6D : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_6D(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)V30_ENTREE16(v30.dw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep 6E : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_6E(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE8(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep 6F : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_6F(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_SORTIE16(v30.dw, s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xAu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep A4 : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_A4(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x8u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep A5 : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_A5(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(s1_value));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0x10u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep A6 : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_A6(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.z);
}

static /* rep A7 : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_A7(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_destination = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_destination - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_destination, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_destination, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_destination ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			V30_CYCLES_G(0xEu);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.z);
}

static /* rep AA : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AA(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint8_t)((uint32_t)(uint8_t)(v30.aw)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep AB : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AB(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			V30_ECRIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu), (uint16_t)(v30.aw));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s1_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s1_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep AC : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AC(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE8(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(((uint32_t)(((uint32_t)(v30.aw) & 0xFF00u)) | s1_value));
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep AD : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AD(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_value = V30_LIRE16(((uint32_t)((uint32_t)(base + v30.ix)) & 0xFFFFFu));
			v30.aw = (uint16_t)(s1_value);
			v30.ix = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.ix) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s2_cycles = ((((v30.ix) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s2_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (1) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (1);
}

static /* rep AE : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AE(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE8(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = (uint32_t)(uint8_t)(v30.aw);
			const uint32_t s3_difference = (uint32_t)(uint8_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub8(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub8(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint8_t)(v30_shr32(s3_difference, 0x7u))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite(s3_difference));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFFu : 0x1u)));
			V30_CYCLES_G(0x4u);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.z);
}

static /* rep AF : do_rep de MAME, un tour à la fois */
int v30i_rep_F3_AF(uint32_t base)
{
	uint32_t c_ = v30.cw;
	(void)base;
	V30_CYCLES_G(2);
	if (c_)
		do
		{
			const uint32_t s1_source = V30_LIRE16(((uint32_t)((uint32_t)((uint32_t)((uint32_t)(v30_shl32(v30.ds1, 0x4u))) + v30.iy)) & 0xFFFFFu));
			const uint32_t s2_left = v30.aw;
			const uint32_t s3_difference = (uint32_t)(uint16_t)(s2_left - s1_source);
			v30.cy = (uint8_t)(v30_carry_sub16(s2_left, s1_source, 0x0u));
			v30.ov = (uint8_t)(v30_overflow_sub16(s2_left, s1_source, 0x0u));
			v30.ac = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(((uint32_t)((s2_left ^ s1_source)) ^ s3_difference), 0x4u))) & 1u));
			v30.s = (uint8_t)((((uint32_t)(uint16_t)(v30_shr32(s3_difference, 0xFu))) & 1u));
			v30.z = (uint8_t)((uint32_t)(s3_difference == 0x0u));
			v30.p = (uint8_t)(v30_parite((uint32_t)(uint8_t)(s3_difference)));
			v30.iy = (uint16_t)((uint32_t)(uint16_t)((uint32_t)(v30.iy) + ((v30.dir) ? 0xFFFEu : 0x2u)));
			const uint32_t s4_cycles = ((((v30.iy) & 1u)) ? 0x8u : 0x4u);
			V30_CYCLES_G(s4_cycles);
			c_ = (c_ - 1u) & 0xFFFFu;
		} while (c_ > 0 && (v30.z) && V30_BUDGET());
	v30.cw = (uint16_t)c_;
	return c_ != 0 && (v30.z);
}

static int (*const V30I_CHAINES[4][256])(uint32_t) = {
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_F2_6C, v30i_rep_F2_6D, v30i_rep_F2_6E, v30i_rep_F2_6F, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_F2_A4, v30i_rep_F2_A5, v30i_rep_F2_A6, v30i_rep_F2_A7, NULL, NULL, v30i_rep_F2_AA, v30i_rep_F2_AB, v30i_rep_F2_AC, v30i_rep_F2_AD, v30i_rep_F2_AE, v30i_rep_F2_AF, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_F3_6C, v30i_rep_F3_6D, v30i_rep_F3_6E, v30i_rep_F3_6F, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_F3_A4, v30i_rep_F3_A5, v30i_rep_F3_A6, v30i_rep_F3_A7, NULL, NULL, v30i_rep_F3_AA, v30i_rep_F3_AB, v30i_rep_F3_AC, v30i_rep_F3_AD, v30i_rep_F3_AE, v30i_rep_F3_AF, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_64_6C, v30i_rep_64_6D, v30i_rep_64_6E, v30i_rep_64_6F, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_64_A4, v30i_rep_64_A5, v30i_rep_64_A6, v30i_rep_64_A7, NULL, NULL, v30i_rep_64_AA, v30i_rep_64_AB, v30i_rep_64_AC, v30i_rep_64_AD, v30i_rep_64_AE, v30i_rep_64_AF, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_65_6C, v30i_rep_65_6D, v30i_rep_65_6E, v30i_rep_65_6F, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, v30i_rep_65_A4, v30i_rep_65_A5, v30i_rep_65_A6, v30i_rep_65_A7, NULL, NULL, v30i_rep_65_AA, v30i_rep_65_AB, v30i_rep_65_AC, v30i_rep_65_AD, v30i_rep_65_AE, v30i_rep_65_AF, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
};
