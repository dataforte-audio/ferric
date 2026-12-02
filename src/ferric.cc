// generated from file 'src/ferric.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace ferric {
class mydspSIG0 {
	
  private:
	
	int iVec4[2];
	int iRec14[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsmydspSIG0() {
		return 0;
	}
	int getNumOutputsmydspSIG0() {
		return 1;
	}
	
	void instanceInitmydspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iVec4[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
	}
	
	void fillmydspSIG0(int count, double* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec14[0] = (iVec4[1] + iRec14[1]) % 65536;
			table[i1] = std::sin(9.587379924285257e-05 * static_cast<double>(iRec14[0]));
			iVec4[1] = iVec4[0];
			iRec14[1] = iRec14[0];
		}
	}

};

static mydspSIG0* newmydspSIG0() { return (mydspSIG0*)new mydspSIG0(); }
static void deletemydspSIG0(mydspSIG0* dsp) { delete dsp; }

static double ftbl0mydspSIG0[65536];


class Dsp: public PluginLV2 {
private:
	uint32_t fSampleRate;
	int iVec0[2];
	double fConst0;
	double fConst1;
	double fConst2;
	int iRec3[2];
	double fVec1[2];
	double fConst3;
	double fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT	*fHslider0_;
	double fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT	*fHslider1_;
	double fRec5[2];
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fRec7[2];
	double fConst9;
	double fConst10;
	double fConst11;
	double fRec6[2];
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fConst19;
	double fConst20;
	double fConst21;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec12[2];
	double fConst22;
	double fConst23;
	double fConst24;
	double fVec2[2];
	double fConst25;
	double fConst26;
	double fRec13[2];
	int IOTA0;
	double fVec3[524288];
	int iConst27;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT	*fHslider3_;
	double fRec16[2];
	double fConst28;
	double fRec15[2];
	double fConst29;
	double fConst30;
	double fConst31;
	double fRec17[2];
	double fRec18[2];
	double fConst32;
	double fRec19[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT	*fHslider4_;
	double fRec20[2];
	double fRec11[3];
	double fRec21[3];
	double fRec22[3];
	double fVec5[2];
	double fConst33;
	double fConst34;
	double fConst35;
	double fRec10[2];
	double fRec9[3];
	double fConst36;
	double fConst37;
	double fConst38;
	double fVec6[2];
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fConst43;
	double fRec8[2];
	double fVec7[2];
	double fRec25[2];
	double fRec24[3];
	double fVec8[2];
	double fRec23[2];
	double fVec9[2];
	double fConst44;
	double fConst45;
	double fConst46;
	double fRec26[2];
	double fVec10[2];
	double fRec27[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT	*fHslider5_;
	double fRec28[2];
	double fConst47;
	double fConst48;
	double fConst49;
	double fVec11[2];
	double fConst50;
	double fConst51;
	double fRec29[2];
	double fVec12[2];
	double fConst52;
	double fConst53;
	double fConst54;
	double fRec1[2];
	double fConst55;
	double fConst56;
	double fConst57;
	double fRec0[256];
	double fConst58;
	int iConst59;
	int iConst60;
	double fConst61;
	double fConst62;
	int iConst63;
	double fConst64;
	double fVec13[256];
	double fConst65;
	int iConst66;
	int iConst67;
	double fConst68;
	double fConst69;
	int iConst70;
	double fConst71;
	double fVec14[512];
	double fConst72;
	int iConst73;
	int iConst74;
	double fConst75;
	double fConst76;
	int iConst77;
	double fConst78;
	double fVec15[512];
	double fConst79;
	int iConst80;
	int iConst81;
	double fConst82;
	double fConst83;
	int iConst84;
	double fConst85;
	double fVec16[1024];
	double fConst86;
	int iConst87;
	int iConst88;
	double fConst89;
	double fConst90;
	int iConst91;
	double fConst92;
	double fConst93;
	double fConst94;
	double fRec30[2];
	double fRec31[2];
	double fVec17[1024];
	double fConst95;
	int iConst96;
	int iConst97;
	double fConst98;
	double fConst99;
	int iConst100;
	double fConst101;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT	*fHslider6_;
	double fRec32[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT	*fHslider7_;
	double fRec33[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT	*fHslider8_;
	double fRec34[2];

	void connect(uint32_t port,void* data);
	void clear_state_f();
	void init(uint32_t sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1);

	static void clear_state_f_static(PluginLV2*);
	static void init_static(uint32_t sample_rate, PluginLV2*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2*);
	static void del_instance(PluginLV2 *p);
	static void connect_static(uint32_t port,void* data, PluginLV2 *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginLV2() {
	version = PLUGINLV2_VERSION;
	id = "ferric";
	name = N_("Ferric");
	mono_audio = 0;
	stereo_audio = compute_static;
	set_samplerate = init_static;
	activate_plugin = 0;
	connect_ports = connect_static;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) iVec0[l0] = 0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) iRec3[l1] = 0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fVec1[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fRec2[l3] = 0.0;
	for (int l4 = 0; l4 < 2; l4 = l4 + 1) fRec4[l4] = 0.0;
	for (int l5 = 0; l5 < 2; l5 = l5 + 1) fRec5[l5] = 0.0;
	for (int l6 = 0; l6 < 2; l6 = l6 + 1) fRec7[l6] = 0.0;
	for (int l7 = 0; l7 < 2; l7 = l7 + 1) fRec6[l7] = 0.0;
	for (int l8 = 0; l8 < 2; l8 = l8 + 1) fRec12[l8] = 0.0;
	for (int l9 = 0; l9 < 2; l9 = l9 + 1) fVec2[l9] = 0.0;
	for (int l10 = 0; l10 < 2; l10 = l10 + 1) fRec13[l10] = 0.0;
	for (int l11 = 0; l11 < 524288; l11 = l11 + 1) fVec3[l11] = 0.0;
	for (int l14 = 0; l14 < 2; l14 = l14 + 1) fRec16[l14] = 0.0;
	for (int l15 = 0; l15 < 2; l15 = l15 + 1) fRec15[l15] = 0.0;
	for (int l16 = 0; l16 < 2; l16 = l16 + 1) fRec17[l16] = 0.0;
	for (int l17 = 0; l17 < 2; l17 = l17 + 1) fRec18[l17] = 0.0;
	for (int l18 = 0; l18 < 2; l18 = l18 + 1) fRec19[l18] = 0.0;
	for (int l19 = 0; l19 < 2; l19 = l19 + 1) fRec20[l19] = 0.0;
	for (int l20 = 0; l20 < 3; l20 = l20 + 1) fRec11[l20] = 0.0;
	for (int l21 = 0; l21 < 3; l21 = l21 + 1) fRec21[l21] = 0.0;
	for (int l22 = 0; l22 < 3; l22 = l22 + 1) fRec22[l22] = 0.0;
	for (int l23 = 0; l23 < 2; l23 = l23 + 1) fVec5[l23] = 0.0;
	for (int l24 = 0; l24 < 2; l24 = l24 + 1) fRec10[l24] = 0.0;
	for (int l25 = 0; l25 < 3; l25 = l25 + 1) fRec9[l25] = 0.0;
	for (int l26 = 0; l26 < 2; l26 = l26 + 1) fVec6[l26] = 0.0;
	for (int l27 = 0; l27 < 2; l27 = l27 + 1) fRec8[l27] = 0.0;
	for (int l28 = 0; l28 < 2; l28 = l28 + 1) fVec7[l28] = 0.0;
	for (int l29 = 0; l29 < 2; l29 = l29 + 1) fRec25[l29] = 0.0;
	for (int l30 = 0; l30 < 3; l30 = l30 + 1) fRec24[l30] = 0.0;
	for (int l31 = 0; l31 < 2; l31 = l31 + 1) fVec8[l31] = 0.0;
	for (int l32 = 0; l32 < 2; l32 = l32 + 1) fRec23[l32] = 0.0;
	for (int l33 = 0; l33 < 2; l33 = l33 + 1) fVec9[l33] = 0.0;
	for (int l34 = 0; l34 < 2; l34 = l34 + 1) fRec26[l34] = 0.0;
	for (int l35 = 0; l35 < 2; l35 = l35 + 1) fVec10[l35] = 0.0;
	for (int l36 = 0; l36 < 2; l36 = l36 + 1) fRec27[l36] = 0.0;
	for (int l37 = 0; l37 < 2; l37 = l37 + 1) fRec28[l37] = 0.0;
	for (int l38 = 0; l38 < 2; l38 = l38 + 1) fVec11[l38] = 0.0;
	for (int l39 = 0; l39 < 2; l39 = l39 + 1) fRec29[l39] = 0.0;
	for (int l40 = 0; l40 < 2; l40 = l40 + 1) fVec12[l40] = 0.0;
	for (int l41 = 0; l41 < 2; l41 = l41 + 1) fRec1[l41] = 0.0;
	for (int l42 = 0; l42 < 256; l42 = l42 + 1) fRec0[l42] = 0.0;
	for (int l43 = 0; l43 < 256; l43 = l43 + 1) fVec13[l43] = 0.0;
	for (int l44 = 0; l44 < 512; l44 = l44 + 1) fVec14[l44] = 0.0;
	for (int l45 = 0; l45 < 512; l45 = l45 + 1) fVec15[l45] = 0.0;
	for (int l46 = 0; l46 < 1024; l46 = l46 + 1) fVec16[l46] = 0.0;
	for (int l47 = 0; l47 < 2; l47 = l47 + 1) fRec30[l47] = 0.0;
	for (int l48 = 0; l48 < 2; l48 = l48 + 1) fRec31[l48] = 0.0;
	for (int l49 = 0; l49 < 1024; l49 = l49 + 1) fVec17[l49] = 0.0;
	for (int l50 = 0; l50 < 2; l50 = l50 + 1) fRec32[l50] = 0.0;
	for (int l51 = 0; l51 < 2; l51 = l51 + 1) fRec33[l51] = 0.0;
	for (int l52 = 0; l52 < 2; l52 = l52 + 1) fRec34[l52] = 0.0;
}

void Dsp::clear_state_f_static(PluginLV2 *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(uint32_t sample_rate)
{
	mydspSIG0* sig0 = newmydspSIG0();
	sig0->instanceInitmydspSIG0(sample_rate);
	sig0->fillmydspSIG0(65536, ftbl0mydspSIG0);
	deletemydspSIG0(sig0);
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
	fConst1 = 1.0 / std::tan(21.991148575128552 / fConst0);
	fConst2 = 1.0 - fConst1;
	fConst3 = 1.0 / (fConst1 + 1.0);
	fConst4 = std::tan(5654.8667764616275 / fConst0);
	fConst5 = 1.0 / fConst4;
	fConst6 = 1.0 - fConst5;
	fConst7 = 4.656612875245797e-10 / fConst4;
	fConst8 = 1.0 / (fConst5 + 1.0);
	fConst9 = 1.0 / std::tan(28274.33388230814 / fConst0);
	fConst10 = 1.0 - fConst9;
	fConst11 = 1.0 / (fConst9 + 1.0);
	fConst12 = std::tan(267.0353755551324 / fConst0);
	fConst13 = 2.0 * (1.0 - 1.0 / mydsp_faustpower2_f(fConst12));
	fConst14 = 534.0707511102648 / fConst0;
	fConst15 = fConst0 * std::sin(fConst14);
	fConst16 = 172.78759594743863 / fConst15;
	fConst17 = 1.0 / fConst12;
	fConst18 = (fConst17 - fConst16) / fConst12 + 1.0;
	fConst19 = (fConst17 + fConst16) / fConst12 + 1.0;
	fConst20 = 1.0 / fConst19;
	fConst21 = 56548.66776461628 / fConst0;
	fConst22 = std::tan(78.53981633974483 / fConst0);
	fConst23 = 1.0 / fConst22;
	fConst24 = 1.0 - fConst23;
	fConst25 = 0.5 / fConst22;
	fConst26 = 1.0 / (fConst23 + 1.0);
	iConst27 = static_cast<int>(1.8 * fConst0) + 9;
	fConst28 = 1.0 / fConst0;
	fConst29 = 1.0 / std::tan(2.5132741228718345 / fConst0);
	fConst30 = 1.0 - fConst29;
	fConst31 = 1.0 / (fConst29 + 1.0);
	fConst32 = 0.11 / fConst0;
	fConst33 = 1.0 / std::tan(43982.2971502571 / fConst0);
	fConst34 = 1.0 - fConst33;
	fConst35 = 1.0 / (fConst33 + 1.0);
	fConst36 = 230.41596240788613 / fConst15;
	fConst37 = (fConst17 - fConst36) / fConst12 + 1.0;
	fConst38 = (fConst17 + fConst36) / fConst12 + 1.0;
	fConst39 = std::tan(7853.981633974483 / fConst0);
	fConst40 = 1.0 / (fConst39 * fConst19);
	fConst41 = 1.0 / fConst39;
	fConst42 = 1.0 - fConst41;
	fConst43 = 1.0 / (fConst41 + 1.0);
	fConst44 = 1.0 / std::tan(376.99111843077515 / fConst0);
	fConst45 = 1.0 - fConst44;
	fConst46 = 1.0 / (fConst44 + 1.0);
	fConst47 = std::tan(3769.9111843077517 / fConst0);
	fConst48 = 1.0 / fConst47;
	fConst49 = 1.0 - fConst48;
	fConst50 = 3.725290300196638e-12 / fConst47;
	fConst51 = 1.0 / (fConst48 + 1.0);
	fConst52 = 1.0 / std::tan(fConst14);
	fConst53 = 1.0 - fConst52;
	fConst54 = 1.0 / (fConst52 + 1.0);
	fConst55 = 1.0 / std::tan(21991.14857512855 / fConst0);
	fConst56 = 1.0 - fConst55;
	fConst57 = 1.0 / (fConst55 + 1.0);
	fConst58 = 0.0007 * fConst0;
	iConst59 = static_cast<int>(fConst58);
	iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
	fConst61 = std::floor(fConst58);
	fConst62 = fConst58 - fConst61;
	iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
	fConst64 = fConst61 + (1.0 - fConst58);
	fConst65 = 0.0011 * fConst0;
	iConst66 = static_cast<int>(fConst65);
	iConst67 = std::min<int>(4097, std::max<int>(0, iConst66 + 1));
	fConst68 = std::floor(fConst65);
	fConst69 = fConst65 - fConst68;
	iConst70 = std::min<int>(4097, std::max<int>(0, iConst66));
	fConst71 = fConst68 + (1.0 - fConst65);
	fConst72 = 0.0017 * fConst0;
	iConst73 = static_cast<int>(fConst72);
	iConst74 = std::min<int>(4097, std::max<int>(0, iConst73 + 1));
	fConst75 = std::floor(fConst72);
	fConst76 = fConst72 - fConst75;
	iConst77 = std::min<int>(4097, std::max<int>(0, iConst73));
	fConst78 = fConst75 + (1.0 - fConst72);
	fConst79 = 0.0023 * fConst0;
	iConst80 = static_cast<int>(fConst79);
	iConst81 = std::min<int>(4097, std::max<int>(0, iConst80 + 1));
	fConst82 = std::floor(fConst79);
	fConst83 = fConst79 - fConst82;
	iConst84 = std::min<int>(4097, std::max<int>(0, iConst80));
	fConst85 = fConst82 + (1.0 - fConst79);
	fConst86 = 0.0031 * fConst0;
	iConst87 = static_cast<int>(fConst86);
	iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
	fConst89 = std::floor(fConst86);
	fConst90 = fConst86 - fConst89;
	iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
	fConst92 = fConst89 + (1.0 - fConst86);
	fConst93 = 1.0 / std::tan(11938.052083641214 / fConst0);
	fConst94 = (1.0 - fConst93) / (fConst93 + 1.0);
	fConst95 = 0.0043 * fConst0;
	iConst96 = static_cast<int>(fConst95);
	iConst97 = std::min<int>(4097, std::max<int>(0, iConst96));
	fConst98 = std::floor(fConst95);
	fConst99 = fConst98 + (1.0 - fConst95);
	iConst100 = std::min<int>(4097, std::max<int>(0, iConst96 + 1));
	fConst101 = fConst95 - fConst98;
	IOTA0 = 0;
	clear_state_f();
}

void Dsp::init_static(uint32_t sample_rate, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

void always_inline Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1)
{
#define fHslider0 (*fHslider0_)
#define fHslider1 (*fHslider1_)
#define fHslider2 (*fHslider2_)
#define fHslider3 (*fHslider3_)
#define fEntry0 (*fEntry0_)
#define fEntry1 (*fEntry1_)
#define fHslider4 (*fHslider4_)
#define fHslider5 (*fHslider5_)
#define fHslider6 (*fHslider6_)
#define fHslider7 (*fHslider7_)
#define fHslider8 (*fHslider8_)
	double fSlow0 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	double fSlow1 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	double fSlow2 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow3 = 0.0010000000000000009 * static_cast<double>(fHslider3);
	int iSlow4 = static_cast<int>(static_cast<double>(fEntry0) + 0.5);
	int iSlow5 = iSlow4 == 0;
	int iSlow6 = iSlow4 == 1;
	int iSlow7 = static_cast<int>(static_cast<double>(fEntry1) + 0.5);
	int iSlow8 = iSlow7 == 0;
	double fSlow9 = 0.0010000000000000009 * static_cast<double>(fHslider4);
	int iSlow10 = iSlow7 == 1;
	double fSlow11 = ((iSlow8) ? 0.5 : ((iSlow10) ? 0.667 : 0.333));
	double fSlow12 = ((iSlow5) ? ((iSlow10) ? 1.0 : 0.0) : ((iSlow6) ? 1.0 : 0.0));
	double fSlow13 = ((iSlow5) ? ((iSlow7 == 2) ? 1.0 : 0.0) : 0.0);
	double fSlow14 = 0.0010000000000000009 * static_cast<double>(fHslider5);
	double fSlow15 = 0.0010000000000000009 * static_cast<double>(fHslider6);
	double fSlow16 = 0.0010000000000000009 * static_cast<double>(fHslider7);
	double fSlow17 = 0.0010000000000000009 * static_cast<double>(fHslider8);
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		iVec0[0] = 1;
		iRec3[0] = 1103515245 * iRec3[1] + 12345;
		double fTemp0 = static_cast<double>(iRec3[0]);
		fVec1[0] = fTemp0;
		double fTemp1 = 4.656612875245797e-10 * (fTemp0 + fVec1[1]);
		fRec2[0] = fConst3 * (fTemp1 - fConst2 * fRec2[1]);
		fRec4[0] = fSlow0 + 0.999 * fRec4[1];
		fRec5[0] = fSlow1 + 0.999 * fRec5[1];
		fRec7[0] = fConst8 * (fConst7 * (fTemp0 - fVec1[1]) - fConst6 * fRec7[1]);
		fRec6[0] = -(fConst11 * (fConst10 * fRec6[1] - (fRec7[0] + fRec7[1])));
		double fTemp2 = fRec6[0] * (8.999999999999999e-05 * fRec5[0] + 0.0005);
		double fTemp3 = fConst13 * fRec9[1];
		double fTemp4 = std::tan(fConst21 * std::pow(0.1111111111111111, 0.1 * fRec5[0]));
		double fTemp5 = 1.0 / fTemp4;
		double fTemp6 = (fTemp5 + 1.414213562373095) / fTemp4 + 1.0;
		double fTemp7 = 1.0 - 1.0 / mydsp_faustpower2_f(fTemp4);
		double fTemp8 = (fTemp5 + -1.414213562373095) / fTemp4 + 1.0;
		fRec12[0] = fSlow2 + 0.999 * fRec12[1];
		double fTemp9 = 0.125 * fRec12[0] + 0.85;
		double fTemp10 = static_cast<double>(input1[i0]);
		double fTemp11 = static_cast<double>(input0[i0]);
		double fTemp12 = fTemp11 + fTemp10;
		fVec2[0] = fTemp12;
		fRec13[0] = fConst26 * (fConst25 * (fTemp12 - fVec2[1]) - fConst24 * fRec13[1]);
		double fTemp13 = tanh(fRec13[0] * fTemp9) / fTemp9;
		fVec3[IOTA0 & 524287] = fTemp13;
		int iTemp14 = 1 - iVec0[1];
		fRec16[0] = fSlow3 + 0.999 * fRec16[1];
		double fTemp15 = ((iTemp14) ? 0.0 : fRec15[1] + fConst28 * (0.045 * fRec16[0] + 0.37));
		fRec15[0] = fTemp15 - std::floor(fTemp15);
		fRec17[0] = fConst31 * (fTemp1 - fConst30 * fRec17[1]);
		double fTemp16 = ((iTemp14) ? 0.0 : fRec18[1] + fConst28 * (0.52 * fRec16[0] + 5.7));
		fRec18[0] = fTemp16 - std::floor(fTemp16);
		double fTemp17 = ((iTemp14) ? 0.0 : fConst32 + fRec19[1]);
		fRec19[0] = fTemp17 - std::floor(fTemp17);
		double fTemp18 = 0.1 * fRec16[0] * (0.00035 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec19[0]), 65535))] + 0.0005 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec18[0]), 65535))] + 0.0011 * fRec17[0] + 0.0016 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec15[0]), 65535))]) + 1.0;
		fRec20[0] = fSlow9 + 0.999 * fRec20[1];
		double fTemp19 = 0.1 * fRec20[0];
		double fTemp20 = std::pow(5.0, fTemp19);
		double fTemp21 = std::max<double>(1.0, fConst0 * ((iSlow5) ? 0.05 * fTemp20 : ((iSlow6) ? 0.24 * fSlow11 * fTemp20 : ((iSlow8) ? 0.025 * std::pow(30.8, fTemp19) : 0.05 * std::pow(3e+01, fTemp19)))) * fTemp18);
		int iTemp22 = static_cast<int>(fTemp21);
		double fTemp23 = std::floor(fTemp21);
		fRec11[0] = fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp22))) & 524287] * (fTemp23 + (1.0 - fTemp21)) + (fTemp21 - fTemp23) * fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp22 + 1))) & 524287] - (fRec11[2] * fTemp8 + 2.0 * fRec11[1] * fTemp7) / fTemp6;
		double fTemp24 = fRec11[2] + fRec11[0] + 2.0 * fRec11[1];
		double fTemp25 = std::max<double>(1.0, fConst0 * fTemp18 * ((iSlow5) ? 0.15000000000000002 * fTemp20 : ((iSlow6) ? 0.24 * fTemp20 : 0.0)));
		int iTemp26 = static_cast<int>(fTemp25);
		double fTemp27 = std::floor(fTemp25);
		fRec21[0] = fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp26))) & 524287] * (fTemp27 + (1.0 - fTemp25)) + (fTemp25 - fTemp27) * fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp26 + 1))) & 524287] - (fTemp8 * fRec21[2] + 2.0 * fTemp7 * fRec21[1]) / fTemp6;
		double fTemp28 = fSlow12 * (fRec21[2] + fRec21[0] + 2.0 * fRec21[1]);
		double fTemp29 = std::max<double>(1.0, fConst0 * fTemp18 * ((iSlow5) ? 0.30000000000000004 * fTemp20 : 0.0));
		int iTemp30 = static_cast<int>(fTemp29);
		double fTemp31 = std::floor(fTemp29);
		fRec22[0] = fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp30))) & 524287] * (fTemp31 + (1.0 - fTemp29)) + (fTemp29 - fTemp31) * fVec3[(IOTA0 - std::min<int>(iConst27, std::max<int>(0, iTemp30 + 1))) & 524287] - (fTemp8 * fRec22[2] + 2.0 * fTemp7 * fRec22[1]) / fTemp6;
		double fTemp32 = fSlow13 * (fRec22[2] + fRec22[0] + 2.0 * fRec22[1]);
		double fTemp33 = 1.0 - 0.03 * fRec12[0];
		double fTemp34 = fTemp33 * (fTemp32 + fTemp28 + 0.72 * fTemp24) / fTemp6;
		fVec5[0] = fTemp34;
		fRec10[0] = -(fConst35 * (fConst34 * fRec10[1] - (fTemp34 + fVec5[1])));
		fRec9[0] = fRec10[0] - fConst20 * (fConst18 * fRec9[2] + fTemp3);
		double fTemp35 = fTemp3 + fConst38 * fRec9[0] + fConst37 * fRec9[2];
		fVec6[0] = fTemp35;
		fRec8[0] = -(fConst43 * (fConst42 * fRec8[1] - fConst40 * (fTemp35 - fVec6[1])));
		double fTemp36 = fConst13 * fRec24[1];
		double fTemp37 = fTemp33 * (fTemp24 + 0.72 * fTemp28 + fTemp32) / fTemp6;
		fVec7[0] = fTemp37;
		fRec25[0] = -(fConst35 * (fConst34 * fRec25[1] - (fTemp37 + fVec7[1])));
		fRec24[0] = fRec25[0] - fConst20 * (fConst18 * fRec24[2] + fTemp36);
		double fTemp38 = fTemp36 + fConst38 * fRec24[0] + fConst37 * fRec24[2];
		fVec8[0] = fTemp38;
		fRec23[0] = -(fConst43 * (fConst42 * fRec23[1] - fConst40 * (fTemp38 - fVec8[1])));
		double fTemp39 = std::pow(1e+01, 0.05 * (3.0 - 0.8 * fRec12[0])) + -1.0;
		double fTemp40 = fRec8[0] * fTemp39;
		double fTemp41 = fConst20 * fTemp35;
		double fTemp42 = fTemp41 + fTemp40;
		fVec9[0] = fTemp42;
		fRec26[0] = -(fConst46 * (fConst45 * fRec26[1] - (fTemp42 + fVec9[1])));
		double fTemp43 = fConst20 * fTemp38 + fRec23[0] * fTemp39;
		fVec10[0] = fTemp43;
		fRec27[0] = -(fConst46 * (fConst45 * fRec27[1] - (fTemp43 + fVec10[1])));
		fRec28[0] = fSlow14 + 0.999 * fRec28[1];
		double fTemp44 = std::pow(1e+01, 0.06000000000000001 * (fRec28[0] + -5.0)) + -1.0;
		double fTemp45 = fRec4[0] * fTemp0 * static_cast<double>((4.656612875245797e-10 * fTemp0) > 0.9993);
		fVec11[0] = fTemp45;
		fRec29[0] = fConst51 * (fConst50 * (fTemp45 - fVec11[1]) - fConst49 * fRec29[1]);
		double fTemp46 = fRec29[0] + 0.5 * (fConst20 * (fTemp38 + fTemp35) + fTemp44 * (fRec27[0] + fRec26[0]) + fTemp39 * (fRec23[0] + fRec8[0]) + 2.0 * fTemp2) * (1.0 - 0.05500000000000001 * fRec4[0] * std::max<double>(0.0, 1.3333333333333333 * (fRec2[0] + -0.25)));
		fVec12[0] = fTemp46;
		fRec1[0] = -(fConst54 * (fConst53 * fRec1[1] - fConst52 * (fTemp46 - fVec12[1])));
		fRec0[IOTA0 & 255] = -(fConst57 * (fConst56 * fRec0[(IOTA0 - 1) & 255] - (fRec1[0] + fRec1[1])));
		double fTemp47 = fConst64 * fRec0[(IOTA0 - iConst63) & 255] + fConst62 * fRec0[(IOTA0 - iConst60) & 255];
		double fTemp48 = 0.6 * fRec0[IOTA0 & 255];
		double fTemp49 = fTemp47 - fTemp48;
		fVec13[IOTA0 & 255] = fTemp49;
		double fTemp50 = fConst71 * fVec13[(IOTA0 - iConst70) & 255] + fConst69 * fVec13[(IOTA0 - iConst67) & 255] - 0.55 * (fTemp48 - fTemp47);
		fVec14[IOTA0 & 511] = fTemp50;
		double fTemp51 = fConst78 * fVec14[(IOTA0 - iConst77) & 511] + fConst76 * fVec14[(IOTA0 - iConst74) & 511];
		double fTemp52 = 0.5 * fTemp50;
		double fTemp53 = fTemp51 - fTemp52;
		fVec15[IOTA0 & 511] = fTemp53;
		double fTemp54 = fConst85 * fVec15[(IOTA0 - iConst84) & 511] + fConst83 * fVec15[(IOTA0 - iConst81) & 511] - 0.45 * (fTemp52 - fTemp51);
		fVec16[IOTA0 & 1023] = fTemp54;
		double fTemp55 = fConst92 * fVec16[(IOTA0 - iConst91) & 1023] + fConst90 * fVec16[(IOTA0 - iConst88) & 1023];
		double fTemp56 = 0.4 * fTemp54;
		fRec30[0] = -(fConst94 * fRec30[1]);
		fRec31[0] = -(fConst94 * fRec31[1]);
		double fTemp57 = fTemp55 - fTemp56;
		fVec17[IOTA0 & 1023] = fTemp57;
		fRec32[0] = fSlow15 + 0.999 * fRec32[1];
		double fTemp58 = 0.04050000000000001 * fRec32[0] * (fConst101 * fVec17[(IOTA0 - iConst100) & 1023] + fConst99 * fVec17[(IOTA0 - iConst97) & 1023] + 0.72 * fRec31[0] + 0.68 * fRec30[0] - 0.35 * (fTemp56 - fTemp55));
		fRec33[0] = fSlow16 + 0.999 * fRec33[1];
		double fTemp59 = mydsp_faustpower3_f(0.1 * fRec33[0]);
		double fTemp60 = 1.0 - fTemp59;
		fRec34[0] = fSlow17 + 0.999 * fRec34[1];
		double fTemp61 = std::pow(1e+01, 0.030000000000000006 * (fRec34[0] + -5.0));
		output0[i0] = static_cast<FAUSTFLOAT>(fTemp61 * (fTemp11 * fTemp60 + fTemp59 * (fTemp43 + fRec27[0] * fTemp44 + fTemp2 + fTemp58)));
		output1[i0] = static_cast<FAUSTFLOAT>(fTemp61 * (fTemp10 * fTemp60 + fTemp59 * (fRec26[0] * fTemp44 + fTemp40 + fTemp2 + fTemp41 + fTemp58)));
		iVec0[1] = iVec0[0];
		iRec3[1] = iRec3[0];
		fVec1[1] = fVec1[0];
		fRec2[1] = fRec2[0];
		fRec4[1] = fRec4[0];
		fRec5[1] = fRec5[0];
		fRec7[1] = fRec7[0];
		fRec6[1] = fRec6[0];
		fRec12[1] = fRec12[0];
		fVec2[1] = fVec2[0];
		fRec13[1] = fRec13[0];
		IOTA0 = IOTA0 + 1;
		fRec16[1] = fRec16[0];
		fRec15[1] = fRec15[0];
		fRec17[1] = fRec17[0];
		fRec18[1] = fRec18[0];
		fRec19[1] = fRec19[0];
		fRec20[1] = fRec20[0];
		fRec11[2] = fRec11[1];
		fRec11[1] = fRec11[0];
		fRec21[2] = fRec21[1];
		fRec21[1] = fRec21[0];
		fRec22[2] = fRec22[1];
		fRec22[1] = fRec22[0];
		fVec5[1] = fVec5[0];
		fRec10[1] = fRec10[0];
		fRec9[2] = fRec9[1];
		fRec9[1] = fRec9[0];
		fVec6[1] = fVec6[0];
		fRec8[1] = fRec8[0];
		fVec7[1] = fVec7[0];
		fRec25[1] = fRec25[0];
		fRec24[2] = fRec24[1];
		fRec24[1] = fRec24[0];
		fVec8[1] = fVec8[0];
		fRec23[1] = fRec23[0];
		fVec9[1] = fVec9[0];
		fRec26[1] = fRec26[0];
		fVec10[1] = fVec10[0];
		fRec27[1] = fRec27[0];
		fRec28[1] = fRec28[0];
		fVec11[1] = fVec11[0];
		fRec29[1] = fRec29[0];
		fVec12[1] = fVec12[0];
		fRec1[1] = fRec1[0];
		fRec30[1] = fRec30[0];
		fRec31[1] = fRec31[0];
		fRec32[1] = fRec32[0];
		fRec33[1] = fRec33[0];
		fRec34[1] = fRec34[0];
	}
#undef fHslider0
#undef fHslider1
#undef fHslider2
#undef fHslider3
#undef fEntry0
#undef fEntry1
#undef fHslider4
#undef fHslider5
#undef fHslider6
#undef fHslider7
#undef fHslider8
}

void __rt_func Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, input1, output0, output1);
}


void Dsp::connect(uint32_t port,void* data)
{
	switch ((PortIndex)port)
	{
	case AGE: 
		fHslider1_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case BIAS: 
		fHslider2_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case BOOST: 
		fHslider8_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case CRINKLE: 
		fHslider0_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case LOWEND: 
		fHslider5_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case MIX: 
		fHslider7_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case SPRING: 
		fHslider6_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case TIME: 
		fHslider4_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case WOW: 
		fHslider3_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case HEAD: 
		fEntry0_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	case MODE: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	default:
		break;
	}
}

void Dsp::connect_static(uint32_t port,void* data, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->connect(port, data);
}


PluginLV2 *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginLV2 *p)
{
	delete static_cast<Dsp*>(p);
}

/*
typedef enum
{
   AGE, 
   BIAS, 
   BOOST, 
   CRINKLE, 
   HEAD, 
   LOWEND, 
   MIX, 
   MODE, 
   SPRING, 
   TIME, 
   WOW, 
} PortIndex;
*/

} // end namespace ferric
