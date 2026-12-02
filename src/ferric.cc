// generated from file 'src/ferric.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace ferric {
class mydspSIG0 {
	
  private:
	
	int iVec4[2];
	int iRec16[2];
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
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iVec4[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
	}
	
	void fillmydspSIG0(int count, double* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec16[0] = (iVec4[1] + iRec16[1]) % 65536;
			table[i1] = std::sin(9.587379924285257e-05 * static_cast<double>(iRec16[0]));
			iVec4[1] = iVec4[0];
			iRec16[1] = iRec16[0];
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
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	double fConst21;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec13[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT	*fHslider3_;
	double fRec15[2];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT	*fEntry2_;
	double fVec2[2];
	double fConst22;
	double fConst23;
	double fConst24;
	double fRec14[2];
	int IOTA0;
	double fVec3[4194304];
	int iConst25;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT	*fHslider4_;
	double fRec18[2];
	double fConst26;
	double fRec17[2];
	double fConst27;
	double fConst28;
	double fConst29;
	double fRec19[2];
	double fRec20[2];
	double fConst30;
	double fRec21[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT	*fHslider5_;
	double fRec22[2];
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT	*fHslider6_;
	double fRec23[2];
	double fRec12[3];
	double fRec11[2];
	double fVec5[2];
	double fRec26[2];
	double fVec6[524288];
	int iConst31;
	double fRec25[3];
	double fRec24[2];
	double fVec7[2];
	double fRec29[2];
	double fVec8[524288];
	double fRec28[3];
	double fRec27[2];
	double fVec9[2];
	double fConst32;
	double fConst33;
	double fConst34;
	double fRec10[2];
	double fRec9[3];
	double fConst35;
	double fConst36;
	double fConst37;
	double fVec10[2];
	double fConst38;
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fRec8[2];
	double fVec11[2];
	double fRec32[2];
	double fRec31[3];
	double fVec12[2];
	double fRec30[2];
	double fVec13[2];
	double fConst43;
	double fConst44;
	double fConst45;
	double fRec33[2];
	double fVec14[2];
	double fRec34[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT	*fHslider7_;
	double fRec35[2];
	double fConst46;
	double fConst47;
	double fConst48;
	double fVec15[2];
	double fConst49;
	double fConst50;
	double fRec36[2];
	double fVec16[2];
	double fConst51;
	double fConst52;
	double fConst53;
	double fRec1[2];
	double fConst54;
	double fConst55;
	double fConst56;
	double fRec0[256];
	double fConst57;
	int iConst58;
	int iConst59;
	double fConst60;
	double fConst61;
	int iConst62;
	double fConst63;
	double fVec17[256];
	double fConst64;
	int iConst65;
	int iConst66;
	double fConst67;
	double fConst68;
	int iConst69;
	double fConst70;
	double fVec18[512];
	double fConst71;
	int iConst72;
	int iConst73;
	double fConst74;
	double fConst75;
	int iConst76;
	double fConst77;
	double fVec19[512];
	double fConst78;
	int iConst79;
	int iConst80;
	double fConst81;
	double fConst82;
	int iConst83;
	double fConst84;
	double fVec20[1024];
	double fConst85;
	int iConst86;
	int iConst87;
	double fConst88;
	double fConst89;
	int iConst90;
	double fConst91;
	double fConst92;
	double fConst93;
	double fRec37[2];
	double fRec38[2];
	double fVec21[1024];
	double fConst94;
	int iConst95;
	int iConst96;
	double fConst97;
	double fConst98;
	int iConst99;
	double fConst100;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT	*fHslider8_;
	double fRec39[2];
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT	*fHslider9_;
	double fRec40[2];
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT	*fHslider10_;
	double fRec41[2];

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
	for (int l8 = 0; l8 < 2; l8 = l8 + 1) fRec13[l8] = 0.0;
	for (int l9 = 0; l9 < 2; l9 = l9 + 1) fRec15[l9] = 0.0;
	for (int l10 = 0; l10 < 2; l10 = l10 + 1) fVec2[l10] = 0.0;
	for (int l11 = 0; l11 < 2; l11 = l11 + 1) fRec14[l11] = 0.0;
	for (int l12 = 0; l12 < 4194304; l12 = l12 + 1) fVec3[l12] = 0.0;
	for (int l15 = 0; l15 < 2; l15 = l15 + 1) fRec18[l15] = 0.0;
	for (int l16 = 0; l16 < 2; l16 = l16 + 1) fRec17[l16] = 0.0;
	for (int l17 = 0; l17 < 2; l17 = l17 + 1) fRec19[l17] = 0.0;
	for (int l18 = 0; l18 < 2; l18 = l18 + 1) fRec20[l18] = 0.0;
	for (int l19 = 0; l19 < 2; l19 = l19 + 1) fRec21[l19] = 0.0;
	for (int l20 = 0; l20 < 2; l20 = l20 + 1) fRec22[l20] = 0.0;
	for (int l21 = 0; l21 < 2; l21 = l21 + 1) fRec23[l21] = 0.0;
	for (int l22 = 0; l22 < 3; l22 = l22 + 1) fRec12[l22] = 0.0;
	for (int l23 = 0; l23 < 2; l23 = l23 + 1) fRec11[l23] = 0.0;
	for (int l24 = 0; l24 < 2; l24 = l24 + 1) fVec5[l24] = 0.0;
	for (int l25 = 0; l25 < 2; l25 = l25 + 1) fRec26[l25] = 0.0;
	for (int l26 = 0; l26 < 524288; l26 = l26 + 1) fVec6[l26] = 0.0;
	for (int l27 = 0; l27 < 3; l27 = l27 + 1) fRec25[l27] = 0.0;
	for (int l28 = 0; l28 < 2; l28 = l28 + 1) fRec24[l28] = 0.0;
	for (int l29 = 0; l29 < 2; l29 = l29 + 1) fVec7[l29] = 0.0;
	for (int l30 = 0; l30 < 2; l30 = l30 + 1) fRec29[l30] = 0.0;
	for (int l31 = 0; l31 < 524288; l31 = l31 + 1) fVec8[l31] = 0.0;
	for (int l32 = 0; l32 < 3; l32 = l32 + 1) fRec28[l32] = 0.0;
	for (int l33 = 0; l33 < 2; l33 = l33 + 1) fRec27[l33] = 0.0;
	for (int l34 = 0; l34 < 2; l34 = l34 + 1) fVec9[l34] = 0.0;
	for (int l35 = 0; l35 < 2; l35 = l35 + 1) fRec10[l35] = 0.0;
	for (int l36 = 0; l36 < 3; l36 = l36 + 1) fRec9[l36] = 0.0;
	for (int l37 = 0; l37 < 2; l37 = l37 + 1) fVec10[l37] = 0.0;
	for (int l38 = 0; l38 < 2; l38 = l38 + 1) fRec8[l38] = 0.0;
	for (int l39 = 0; l39 < 2; l39 = l39 + 1) fVec11[l39] = 0.0;
	for (int l40 = 0; l40 < 2; l40 = l40 + 1) fRec32[l40] = 0.0;
	for (int l41 = 0; l41 < 3; l41 = l41 + 1) fRec31[l41] = 0.0;
	for (int l42 = 0; l42 < 2; l42 = l42 + 1) fVec12[l42] = 0.0;
	for (int l43 = 0; l43 < 2; l43 = l43 + 1) fRec30[l43] = 0.0;
	for (int l44 = 0; l44 < 2; l44 = l44 + 1) fVec13[l44] = 0.0;
	for (int l45 = 0; l45 < 2; l45 = l45 + 1) fRec33[l45] = 0.0;
	for (int l46 = 0; l46 < 2; l46 = l46 + 1) fVec14[l46] = 0.0;
	for (int l47 = 0; l47 < 2; l47 = l47 + 1) fRec34[l47] = 0.0;
	for (int l48 = 0; l48 < 2; l48 = l48 + 1) fRec35[l48] = 0.0;
	for (int l49 = 0; l49 < 2; l49 = l49 + 1) fVec15[l49] = 0.0;
	for (int l50 = 0; l50 < 2; l50 = l50 + 1) fRec36[l50] = 0.0;
	for (int l51 = 0; l51 < 2; l51 = l51 + 1) fVec16[l51] = 0.0;
	for (int l52 = 0; l52 < 2; l52 = l52 + 1) fRec1[l52] = 0.0;
	for (int l53 = 0; l53 < 256; l53 = l53 + 1) fRec0[l53] = 0.0;
	for (int l54 = 0; l54 < 256; l54 = l54 + 1) fVec17[l54] = 0.0;
	for (int l55 = 0; l55 < 512; l55 = l55 + 1) fVec18[l55] = 0.0;
	for (int l56 = 0; l56 < 512; l56 = l56 + 1) fVec19[l56] = 0.0;
	for (int l57 = 0; l57 < 1024; l57 = l57 + 1) fVec20[l57] = 0.0;
	for (int l58 = 0; l58 < 2; l58 = l58 + 1) fRec37[l58] = 0.0;
	for (int l59 = 0; l59 < 2; l59 = l59 + 1) fRec38[l59] = 0.0;
	for (int l60 = 0; l60 < 1024; l60 = l60 + 1) fVec21[l60] = 0.0;
	for (int l61 = 0; l61 < 2; l61 = l61 + 1) fRec39[l61] = 0.0;
	for (int l62 = 0; l62 < 2; l62 = l62 + 1) fRec40[l62] = 0.0;
	for (int l63 = 0; l63 < 2; l63 = l63 + 1) fRec41[l63] = 0.0;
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
	fConst22 = 1.0 / std::tan(78.53981633974483 / fConst0);
	fConst23 = 1.0 - fConst22;
	fConst24 = 1.0 / (fConst22 + 1.0);
	iConst25 = static_cast<int>(20.5 * fConst0) + 9;
	fConst26 = 1.0 / fConst0;
	fConst27 = 1.0 / std::tan(2.5132741228718345 / fConst0);
	fConst28 = 1.0 - fConst27;
	fConst29 = 1.0 / (fConst27 + 1.0);
	fConst30 = 0.11 / fConst0;
	iConst31 = static_cast<int>(1.8 * fConst0) + 9;
	fConst32 = 1.0 / std::tan(43982.2971502571 / fConst0);
	fConst33 = 1.0 - fConst32;
	fConst34 = 1.0 / (fConst32 + 1.0);
	fConst35 = 230.41596240788613 / fConst15;
	fConst36 = (fConst17 - fConst35) / fConst12 + 1.0;
	fConst37 = (fConst17 + fConst35) / fConst12 + 1.0;
	fConst38 = std::tan(7853.981633974483 / fConst0);
	fConst39 = 1.0 / (fConst38 * fConst19);
	fConst40 = 1.0 / fConst38;
	fConst41 = 1.0 - fConst40;
	fConst42 = 1.0 / (fConst40 + 1.0);
	fConst43 = 1.0 / std::tan(376.99111843077515 / fConst0);
	fConst44 = 1.0 - fConst43;
	fConst45 = 1.0 / (fConst43 + 1.0);
	fConst46 = std::tan(3769.9111843077517 / fConst0);
	fConst47 = 1.0 / fConst46;
	fConst48 = 1.0 - fConst47;
	fConst49 = 3.725290300196638e-12 / fConst46;
	fConst50 = 1.0 / (fConst47 + 1.0);
	fConst51 = 1.0 / std::tan(fConst14);
	fConst52 = 1.0 - fConst51;
	fConst53 = 1.0 / (fConst51 + 1.0);
	fConst54 = 1.0 / std::tan(21991.14857512855 / fConst0);
	fConst55 = 1.0 - fConst54;
	fConst56 = 1.0 / (fConst54 + 1.0);
	fConst57 = 0.0007 * fConst0;
	iConst58 = static_cast<int>(fConst57);
	iConst59 = std::min<int>(4097, std::max<int>(0, iConst58 + 1));
	fConst60 = std::floor(fConst57);
	fConst61 = fConst57 - fConst60;
	iConst62 = std::min<int>(4097, std::max<int>(0, iConst58));
	fConst63 = fConst60 + (1.0 - fConst57);
	fConst64 = 0.0011 * fConst0;
	iConst65 = static_cast<int>(fConst64);
	iConst66 = std::min<int>(4097, std::max<int>(0, iConst65 + 1));
	fConst67 = std::floor(fConst64);
	fConst68 = fConst64 - fConst67;
	iConst69 = std::min<int>(4097, std::max<int>(0, iConst65));
	fConst70 = fConst67 + (1.0 - fConst64);
	fConst71 = 0.0017 * fConst0;
	iConst72 = static_cast<int>(fConst71);
	iConst73 = std::min<int>(4097, std::max<int>(0, iConst72 + 1));
	fConst74 = std::floor(fConst71);
	fConst75 = fConst71 - fConst74;
	iConst76 = std::min<int>(4097, std::max<int>(0, iConst72));
	fConst77 = fConst74 + (1.0 - fConst71);
	fConst78 = 0.0023 * fConst0;
	iConst79 = static_cast<int>(fConst78);
	iConst80 = std::min<int>(4097, std::max<int>(0, iConst79 + 1));
	fConst81 = std::floor(fConst78);
	fConst82 = fConst78 - fConst81;
	iConst83 = std::min<int>(4097, std::max<int>(0, iConst79));
	fConst84 = fConst81 + (1.0 - fConst78);
	fConst85 = 0.0031 * fConst0;
	iConst86 = static_cast<int>(fConst85);
	iConst87 = std::min<int>(4097, std::max<int>(0, iConst86 + 1));
	fConst88 = std::floor(fConst85);
	fConst89 = fConst85 - fConst88;
	iConst90 = std::min<int>(4097, std::max<int>(0, iConst86));
	fConst91 = fConst88 + (1.0 - fConst85);
	fConst92 = 1.0 / std::tan(11938.052083641214 / fConst0);
	fConst93 = (1.0 - fConst92) / (fConst92 + 1.0);
	fConst94 = 0.0043 * fConst0;
	iConst95 = static_cast<int>(fConst94);
	iConst96 = std::min<int>(4097, std::max<int>(0, iConst95));
	fConst97 = std::floor(fConst94);
	fConst98 = fConst97 + (1.0 - fConst94);
	iConst99 = std::min<int>(4097, std::max<int>(0, iConst95 + 1));
	fConst100 = fConst94 - fConst97;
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
#define fEntry0 (*fEntry0_)
#define fEntry1 (*fEntry1_)
#define fHslider2 (*fHslider2_)
#define fHslider3 (*fHslider3_)
#define fEntry2 (*fEntry2_)
#define fHslider4 (*fHslider4_)
#define fHslider5 (*fHslider5_)
#define fHslider6 (*fHslider6_)
#define fHslider7 (*fHslider7_)
#define fHslider8 (*fHslider8_)
#define fHslider9 (*fHslider9_)
#define fHslider10 (*fHslider10_)
	double fSlow0 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	double fSlow1 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	int iSlow2 = static_cast<int>(static_cast<double>(fEntry0) + 0.5);
	int iSlow3 = iSlow2 == 2;
	int iSlow4 = static_cast<int>(static_cast<double>(fEntry1) + 0.5);
	int iSlow5 = iSlow4 == 2;
	double fSlow6 = ((iSlow3) ? ((iSlow5) ? 0.5 : 0.0) : 0.0);
	double fSlow7 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow8 = 0.0010000000000000009 * static_cast<double>(fHslider3);
	double fSlow9 = ((iSlow3) ? ((iSlow5) ? ((static_cast<double>(fEntry2) > 0.5) ? 0.0 : 1.0) : 1.0) : 1.0);
	double fSlow10 = 0.0010000000000000009 * static_cast<double>(fHslider4);
	int iSlow11 = iSlow2 == 0;
	int iSlow12 = iSlow2 == 1;
	int iSlow13 = iSlow4 == 0;
	double fSlow14 = 0.0010000000000000009 * static_cast<double>(fHslider5);
	int iSlow15 = iSlow4 == 1;
	double fSlow16 = ((iSlow13) ? 0.5 : ((iSlow15) ? 0.667 : 0.333));
	double fSlow17 = 0.0010000000000000009 * static_cast<double>(fHslider6);
	double fSlow18 = ((iSlow11) ? ((iSlow15) ? 1.0 : 0.0) : ((iSlow12) ? 1.0 : 0.0));
	double fSlow19 = ((iSlow11) ? ((iSlow5) ? 1.0 : 0.0) : 0.0);
	double fSlow20 = 0.0010000000000000009 * static_cast<double>(fHslider7);
	double fSlow21 = 0.0010000000000000009 * static_cast<double>(fHslider8);
	double fSlow22 = 0.0010000000000000009 * static_cast<double>(fHslider9);
	double fSlow23 = 0.0010000000000000009 * static_cast<double>(fHslider10);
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
		double fTemp4 = static_cast<double>(input1[i0]);
		double fTemp5 = static_cast<double>(input0[i0]);
		double fTemp6 = fTemp5 + fTemp4;
		double fTemp7 = std::tan(fConst21 * std::pow(0.1111111111111111, 0.1 * fRec5[0]));
		double fTemp8 = 1.0 / fTemp7;
		double fTemp9 = (fTemp8 + 1.414213562373095) / fTemp7 + 1.0;
		double fTemp10 = 1.0 - 1.0 / mydsp_faustpower2_f(fTemp7);
		double fTemp11 = (fTemp8 + -1.414213562373095) / fTemp7 + 1.0;
		fRec13[0] = fSlow7 + 0.999 * fRec13[1];
		double fTemp12 = 0.125 * fRec13[0] + 0.85;
		fRec15[0] = fSlow8 + 0.999 * fRec15[1];
		double fTemp13 = std::pow(0.1 * fRec15[0], 1.25);
		double fTemp14 = 1.02 * fTemp13;
		double fTemp15 = 0.5 * fSlow9 * fTemp6 + ((iSlow3) ? ((iSlow5) ? 1.0 : fTemp14) : fTemp14) * fRec11[1];
		fVec2[0] = fTemp15;
		fRec14[0] = -(fConst24 * (fConst23 * fRec14[1] - fConst22 * (fTemp15 - fVec2[1])));
		double fTemp16 = tanh(fRec14[0] * fTemp12) / fTemp12;
		fVec3[IOTA0 & 4194303] = fTemp16;
		int iTemp17 = 1 - iVec0[1];
		fRec18[0] = fSlow10 + 0.999 * fRec18[1];
		double fTemp18 = ((iTemp17) ? 0.0 : fRec17[1] + fConst26 * (0.045 * fRec18[0] + 0.37));
		fRec17[0] = fTemp18 - std::floor(fTemp18);
		fRec19[0] = fConst29 * (fTemp1 - fConst28 * fRec19[1]);
		double fTemp19 = ((iTemp17) ? 0.0 : fRec20[1] + fConst26 * (0.52 * fRec18[0] + 5.7));
		fRec20[0] = fTemp19 - std::floor(fTemp19);
		double fTemp20 = ((iTemp17) ? 0.0 : fConst30 + fRec21[1]);
		fRec21[0] = fTemp20 - std::floor(fTemp20);
		double fTemp21 = 0.1 * fRec18[0] * (0.00035 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec21[0]), 65535))] + 0.0005 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec20[0]), 65535))] + 0.0011 * fRec19[0] + 0.0016 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec17[0]), 65535))]) + 1.0;
		fRec22[0] = fSlow14 + 0.999 * fRec22[1];
		double fTemp22 = 0.1 * fRec22[0];
		double fTemp23 = ((iSlow13) ? 0.025 * std::pow(30.8, fTemp22) : 0.05 * std::pow(3e+01, fTemp22));
		double fTemp24 = std::pow(5.0, fTemp22);
		fRec23[0] = fSlow17 + 0.999 * fRec23[1];
		double fTemp25 = std::max<double>(1.0, fConst0 * ((iSlow3) ? ((iSlow5) ? std::min<double>(fRec23[0], ((fRec22[0] < 5.0) ? 1e+01 : 2e+01)) : fTemp23) : ((iSlow11) ? 0.05 * fTemp24 : ((iSlow12) ? 0.24 * fSlow16 * fTemp24 : fTemp23))) * fTemp21);
		int iTemp26 = static_cast<int>(fTemp25);
		double fTemp27 = std::floor(fTemp25);
		fRec12[0] = fVec3[(IOTA0 - std::min<int>(iConst25, std::max<int>(0, iTemp26))) & 4194303] * (fTemp27 + (1.0 - fTemp25)) + (fTemp25 - fTemp27) * fVec3[(IOTA0 - std::min<int>(iConst25, std::max<int>(0, iTemp26 + 1))) & 4194303] - (fRec12[2] * fTemp11 + 2.0 * fRec12[1] * fTemp10) / fTemp9;
		fRec11[0] = (fRec12[2] + fRec12[0] + 2.0 * fRec12[1]) / fTemp9;
		double fTemp28 = fRec11[0] + 0.5 * fSlow6 * fTemp6;
		double fTemp29 = 0.5 * fTemp6;
		double fTemp30 = fTemp29 + 1.02 * fTemp13 * fRec24[1];
		fVec5[0] = fTemp30;
		fRec26[0] = -(fConst24 * (fConst23 * fRec26[1] - fConst22 * (fTemp30 - fVec5[1])));
		double fTemp31 = tanh(fRec26[0] * fTemp12) / fTemp12;
		fVec6[IOTA0 & 524287] = fTemp31;
		double fTemp32 = std::max<double>(1.0, fConst0 * fTemp21 * ((iSlow11) ? 0.15000000000000002 * fTemp24 : ((iSlow12) ? 0.24 * fTemp24 : 0.0)));
		int iTemp33 = static_cast<int>(fTemp32);
		double fTemp34 = std::floor(fTemp32);
		fRec25[0] = fVec6[(IOTA0 - std::min<int>(iConst31, std::max<int>(0, iTemp33))) & 524287] * (fTemp34 + (1.0 - fTemp32)) + (fTemp32 - fTemp34) * fVec6[(IOTA0 - std::min<int>(iConst31, std::max<int>(0, iTemp33 + 1))) & 524287] - (fTemp11 * fRec25[2] + 2.0 * fTemp10 * fRec25[1]) / fTemp9;
		fRec24[0] = (fRec25[2] + fRec25[0] + 2.0 * fRec25[1]) / fTemp9;
		double fTemp35 = fSlow18 * fRec24[0];
		double fTemp36 = fTemp29 + 1.02 * fTemp13 * fRec27[1];
		fVec7[0] = fTemp36;
		fRec29[0] = -(fConst24 * (fConst23 * fRec29[1] - fConst22 * (fTemp36 - fVec7[1])));
		double fTemp37 = tanh(fRec29[0] * fTemp12) / fTemp12;
		fVec8[IOTA0 & 524287] = fTemp37;
		double fTemp38 = std::max<double>(1.0, fConst0 * fTemp21 * ((iSlow11) ? 0.30000000000000004 * fTemp24 : 0.0));
		int iTemp39 = static_cast<int>(fTemp38);
		double fTemp40 = std::floor(fTemp38);
		fRec28[0] = fVec8[(IOTA0 - std::min<int>(iConst31, std::max<int>(0, iTemp39))) & 524287] * (fTemp40 + (1.0 - fTemp38)) + (fTemp38 - fTemp40) * fVec8[(IOTA0 - std::min<int>(iConst31, std::max<int>(0, iTemp39 + 1))) & 524287] - (fTemp11 * fRec28[2] + 2.0 * fTemp10 * fRec28[1]) / fTemp9;
		fRec27[0] = (fRec28[2] + fRec28[0] + 2.0 * fRec28[1]) / fTemp9;
		double fTemp41 = fSlow19 * fRec27[0];
		double fTemp42 = 1.0 - 0.03 * fRec13[0];
		double fTemp43 = fTemp42 * (fTemp41 + fTemp35 + 0.72 * fTemp28);
		fVec9[0] = fTemp43;
		fRec10[0] = -(fConst34 * (fConst33 * fRec10[1] - (fTemp43 + fVec9[1])));
		fRec9[0] = fRec10[0] - fConst20 * (fConst18 * fRec9[2] + fTemp3);
		double fTemp44 = fTemp3 + fConst37 * fRec9[0] + fConst36 * fRec9[2];
		fVec10[0] = fTemp44;
		fRec8[0] = -(fConst42 * (fConst41 * fRec8[1] - fConst39 * (fTemp44 - fVec10[1])));
		double fTemp45 = fConst13 * fRec31[1];
		double fTemp46 = fTemp42 * (fTemp28 + 0.72 * fTemp35 + fTemp41);
		fVec11[0] = fTemp46;
		fRec32[0] = -(fConst34 * (fConst33 * fRec32[1] - (fTemp46 + fVec11[1])));
		fRec31[0] = fRec32[0] - fConst20 * (fConst18 * fRec31[2] + fTemp45);
		double fTemp47 = fTemp45 + fConst37 * fRec31[0] + fConst36 * fRec31[2];
		fVec12[0] = fTemp47;
		fRec30[0] = -(fConst42 * (fConst41 * fRec30[1] - fConst39 * (fTemp47 - fVec12[1])));
		double fTemp48 = std::pow(1e+01, 0.05 * (3.0 - 0.8 * fRec13[0])) + -1.0;
		double fTemp49 = fRec8[0] * fTemp48;
		double fTemp50 = fConst20 * fTemp44;
		double fTemp51 = fTemp50 + fTemp49;
		fVec13[0] = fTemp51;
		fRec33[0] = -(fConst45 * (fConst44 * fRec33[1] - (fTemp51 + fVec13[1])));
		double fTemp52 = fConst20 * fTemp47 + fRec30[0] * fTemp48;
		fVec14[0] = fTemp52;
		fRec34[0] = -(fConst45 * (fConst44 * fRec34[1] - (fTemp52 + fVec14[1])));
		fRec35[0] = fSlow20 + 0.999 * fRec35[1];
		double fTemp53 = std::pow(1e+01, 0.06000000000000001 * (fRec35[0] + -5.0)) + -1.0;
		double fTemp54 = fRec4[0] * fTemp0 * static_cast<double>((4.656612875245797e-10 * fTemp0) > 0.9993);
		fVec15[0] = fTemp54;
		fRec36[0] = fConst50 * (fConst49 * (fTemp54 - fVec15[1]) - fConst48 * fRec36[1]);
		double fTemp55 = fRec36[0] + 0.5 * (fConst20 * (fTemp47 + fTemp44) + fTemp53 * (fRec34[0] + fRec33[0]) + fTemp48 * (fRec30[0] + fRec8[0]) + 2.0 * fTemp2) * (1.0 - 0.05500000000000001 * fRec4[0] * std::max<double>(0.0, 1.3333333333333333 * (fRec2[0] + -0.25)));
		fVec16[0] = fTemp55;
		fRec1[0] = -(fConst53 * (fConst52 * fRec1[1] - fConst51 * (fTemp55 - fVec16[1])));
		fRec0[IOTA0 & 255] = -(fConst56 * (fConst55 * fRec0[(IOTA0 - 1) & 255] - (fRec1[0] + fRec1[1])));
		double fTemp56 = fConst63 * fRec0[(IOTA0 - iConst62) & 255] + fConst61 * fRec0[(IOTA0 - iConst59) & 255];
		double fTemp57 = 0.6 * fRec0[IOTA0 & 255];
		double fTemp58 = fTemp56 - fTemp57;
		fVec17[IOTA0 & 255] = fTemp58;
		double fTemp59 = fConst70 * fVec17[(IOTA0 - iConst69) & 255] + fConst68 * fVec17[(IOTA0 - iConst66) & 255] - 0.55 * (fTemp57 - fTemp56);
		fVec18[IOTA0 & 511] = fTemp59;
		double fTemp60 = fConst77 * fVec18[(IOTA0 - iConst76) & 511] + fConst75 * fVec18[(IOTA0 - iConst73) & 511];
		double fTemp61 = 0.5 * fTemp59;
		double fTemp62 = fTemp60 - fTemp61;
		fVec19[IOTA0 & 511] = fTemp62;
		double fTemp63 = fConst84 * fVec19[(IOTA0 - iConst83) & 511] + fConst82 * fVec19[(IOTA0 - iConst80) & 511] - 0.45 * (fTemp61 - fTemp60);
		fVec20[IOTA0 & 1023] = fTemp63;
		double fTemp64 = fConst91 * fVec20[(IOTA0 - iConst90) & 1023] + fConst89 * fVec20[(IOTA0 - iConst87) & 1023];
		double fTemp65 = 0.4 * fTemp63;
		fRec37[0] = -(fConst93 * fRec37[1]);
		fRec38[0] = -(fConst93 * fRec38[1]);
		double fTemp66 = fTemp64 - fTemp65;
		fVec21[IOTA0 & 1023] = fTemp66;
		fRec39[0] = fSlow21 + 0.999 * fRec39[1];
		double fTemp67 = 0.04050000000000001 * fRec39[0] * (fConst100 * fVec21[(IOTA0 - iConst99) & 1023] + fConst98 * fVec21[(IOTA0 - iConst96) & 1023] + 0.72 * fRec38[0] + 0.68 * fRec37[0] - 0.35 * (fTemp65 - fTemp64));
		fRec40[0] = fSlow22 + 0.999 * fRec40[1];
		double fTemp68 = mydsp_faustpower3_f(0.1 * fRec40[0]);
		double fTemp69 = 1.0 - fTemp68;
		fRec41[0] = fSlow23 + 0.999 * fRec41[1];
		double fTemp70 = std::pow(1e+01, 0.030000000000000006 * (fRec41[0] + -5.0));
		output0[i0] = static_cast<FAUSTFLOAT>(fTemp70 * (fTemp5 * fTemp69 + fTemp68 * (fTemp52 + fRec34[0] * fTemp53 + fTemp2 + fTemp67)));
		output1[i0] = static_cast<FAUSTFLOAT>(fTemp70 * (fTemp4 * fTemp69 + fTemp68 * (fRec33[0] * fTemp53 + fTemp49 + fTemp2 + fTemp50 + fTemp67)));
		iVec0[1] = iVec0[0];
		iRec3[1] = iRec3[0];
		fVec1[1] = fVec1[0];
		fRec2[1] = fRec2[0];
		fRec4[1] = fRec4[0];
		fRec5[1] = fRec5[0];
		fRec7[1] = fRec7[0];
		fRec6[1] = fRec6[0];
		fRec13[1] = fRec13[0];
		fRec15[1] = fRec15[0];
		fVec2[1] = fVec2[0];
		fRec14[1] = fRec14[0];
		IOTA0 = IOTA0 + 1;
		fRec18[1] = fRec18[0];
		fRec17[1] = fRec17[0];
		fRec19[1] = fRec19[0];
		fRec20[1] = fRec20[0];
		fRec21[1] = fRec21[0];
		fRec22[1] = fRec22[0];
		fRec23[1] = fRec23[0];
		fRec12[2] = fRec12[1];
		fRec12[1] = fRec12[0];
		fRec11[1] = fRec11[0];
		fVec5[1] = fVec5[0];
		fRec26[1] = fRec26[0];
		fRec25[2] = fRec25[1];
		fRec25[1] = fRec25[0];
		fRec24[1] = fRec24[0];
		fVec7[1] = fVec7[0];
		fRec29[1] = fRec29[0];
		fRec28[2] = fRec28[1];
		fRec28[1] = fRec28[0];
		fRec27[1] = fRec27[0];
		fVec9[1] = fVec9[0];
		fRec10[1] = fRec10[0];
		fRec9[2] = fRec9[1];
		fRec9[1] = fRec9[0];
		fVec10[1] = fVec10[0];
		fRec8[1] = fRec8[0];
		fVec11[1] = fVec11[0];
		fRec32[1] = fRec32[0];
		fRec31[2] = fRec31[1];
		fRec31[1] = fRec31[0];
		fVec12[1] = fVec12[0];
		fRec30[1] = fRec30[0];
		fVec13[1] = fVec13[0];
		fRec33[1] = fRec33[0];
		fVec14[1] = fVec14[0];
		fRec34[1] = fRec34[0];
		fRec35[1] = fRec35[0];
		fVec15[1] = fVec15[0];
		fRec36[1] = fRec36[0];
		fVec16[1] = fVec16[0];
		fRec1[1] = fRec1[0];
		fRec37[1] = fRec37[0];
		fRec38[1] = fRec38[0];
		fRec39[1] = fRec39[0];
		fRec40[1] = fRec40[0];
		fRec41[1] = fRec41[0];
	}
#undef fHslider0
#undef fHslider1
#undef fEntry0
#undef fEntry1
#undef fHslider2
#undef fHslider3
#undef fEntry2
#undef fHslider4
#undef fHslider5
#undef fHslider6
#undef fHslider7
#undef fHslider8
#undef fHslider9
#undef fHslider10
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
		fHslider10_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case CRINKLE: 
		fHslider0_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case LOWEND: 
		fHslider7_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case MIX: 
		fHslider9_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case REPEATS: 
		fHslider3_ = (float*)data; // , 3.0, 0.0, 1e+01, 0.001 
		break;
	case SOS_LEN: 
		fHslider6_ = (float*)data; // , 1e+01, 0.5, 2e+01, 0.01 
		break;
	case SPRING: 
		fHslider8_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case TIME: 
		fHslider5_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case WOW: 
		fHslider4_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case HEAD: 
		fEntry0_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	case MODE: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	case SOS_CLEAR: 
		fEntry2_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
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
   REPEATS, 
   SOS_CLEAR, 
   SOS_LEN, 
   SPRING, 
   TIME, 
   WOW, 
} PortIndex;
*/

} // end namespace ferric
