// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
// more details.
//
// You should have received a copy of the GNU General Public License along with
// this program. If not, see <http://www.gnu.org/licenses/>
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

// Code for ?

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "locale.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct langInfo
{
//	bool operator < (const langInfo& p) const { return name <  p.name; }
//	bool operator ==(const langInfo& p) const { return name == p.name; }

	DWORD   pid;
	DWORD   sid;
//	tstring name;
//	tstring locale;
	LPCTSTR locale;
};

// ----------------------------------------------------------------------------
static langInfo langInfos[] =
{
	0x36, 0x00, _T("af-ZA"),
	0x1c, 0x00, _T("sq-AL"),
	0x84, 0x01, _T("gsw-FR"),
	0x5e, 0x00, _T("am-ET"),
	0x01, 0x05, _T("ar-DZ"),
	0x01, 0x0f, _T("ar-BH"),
	0x01, 0x03, _T("ar-EG"),
	0x01, 0x02, _T("ar-IQ"),
	0x01, 0x0b, _T("ar-JO"),
	0x01, 0x0d, _T("ar-KW"),
	0x01, 0x0c, _T("ar-LB"),
	0x01, 0x04, _T("ar-LY"),
	0x01, 0x06, _T("ar-MA"),
	0x01, 0x08, _T("ar-OM"),
	0x01, 0x01, _T("ar-SA"),
	0x01, 0x0a, _T("ar-SY"),
	0x01, 0x07, _T("ar-TN"),
	0x01, 0x0e, _T("ar-AE"),
	0x01, 0x09, _T("ar-YE"),
	0x2b, 0x01, _T("hy-AM"),
	0x4d, 0x00, _T("as-IN"),
	0x2c, 0x02, _T("az-AZ"),
	0x2c, 0x01, _T("az-AZ"),
	0x6d, 0x01, _T("ba-RU"),
	0x2d, 0x00, _T("eu-ES"),
	0x23, 0x00, _T("be-BY"),
	0x45, 0x02, _T("bn-BD"),
	0x45, 0x00, _T("bn-IN"),
	0x1a, 0x08, _T("bs-BA"),
	0x1a, 0x05, _T("bs-BA"),
	0x7e, 0x00, _T("br-FR"),
	0x02, 0x01, _T("bg-BG"),
	0x03, 0x01, _T("ca-ES"),
	0x04, 0x02, _T("zh-CN"),
	0x04, 0x04, _T("zh-SG"),
	0x04, 0x03, _T("zh-HK"),
	0x04, 0x05, _T("zh-MO"),
	0x04, 0x01, _T("zh-TW"),
	0x83, 0x00, _T("co-FR"),
	0x1a, 0x01, _T("hr-HR"),
	0x1a, 0x04, _T("hr-BA"),
	0x05, 0x01, _T("cs-CZ"),
	0x06, 0x01, _T("da-DK"),
	0x8c, 0x00, _T("prs-AF"),
	0x65, 0x01, _T("dv-MV"),
	0x13, 0x02, _T("nl-BE"),
	0x13, 0x00, _T("nl-NL"),
	0x09, 0x03, _T("en-AU"),
	0x09, 0x0a, _T("en-BZ"),
	0x09, 0x04, _T("en-CA"),
	0x09, 0x09, _T("en-029"),
	0x09, 0x06, _T("en-IE"),
	0x09, 0x08, _T("en-JM"),
	0x09, 0x05, _T("en-NZ"),
	0x09, 0x0d, _T("en-PH"),
	0x09, 0x07, _T("en-ZA"),
	0x09, 0x0b, _T("en-TT"),
	0x09, 0x02, _T("en-GB"),
	0x09, 0x01, _T("en-US"),
	0x09, 0x0c, _T("en-ZW"),
	0x25, 0x00, _T("et-EE"),
	0x38, 0x01, _T("fo-FO"),
	0x64, 0x01, _T("fil-PH"),
	0x0b, 0x01, _T("fi-FI"),
	0x0c, 0x02, _T("fr-BE"),
	0x0c, 0x03, _T("fr-CA"),
	0x0c, 0x01, _T("fr-FR"),
	0x0c, 0x05, _T("fr-LU"),
	0x0c, 0x06, _T("fr-MC"),
	0x0c, 0x04, _T("fr-CH"),
	0x62, 0x00, _T("fy-NL"),
	0x56, 0x01, _T("gl-ES"),
	0x37, 0x00, _T("ka-GE"),
	0x07, 0x03, _T("de-AT"),
	0x07, 0x00, _T("de-DE"),
	0x07, 0x05, _T("de-LI"),
	0x07, 0x04, _T("de-LU"),
	0x07, 0x02, _T("de-CH"),
	0x08, 0x01, _T("el-GR"),
	0x6f, 0x00, _T("kl-GL"),
	0x47, 0x00, _T("gu-IN"),
	0x68, 0x00, _T("ha-NG"),
	0x0d, 0x01, _T("he-IL"),
	0x39, 0x01, _T("hi-IN"),
	0x0e, 0x00, _T("hu-HU"),
	0x0f, 0x01, _T("is-IS"),
	0x70, 0x01, _T("ig-NG"),
	0x21, 0x00, _T("id-ID"),
	0x5d, 0x02, _T("iu-CA"),
	0x5d, 0x00, _T("iu-CA"),
	0x7f, 0x00, _T("iv-IV"),
	0x3c, 0x02, _T("ga-IE"),
	0x10, 0x00, _T("it-IT"),
	0x10, 0x02, _T("it-CH"),
	0x11, 0x00, _T("ja-JP"),
	0x86, 0x01, _T("qut-GT"),
	0x4b, 0x01, _T("kn-IN"),
	0x3f, 0x00, _T("kk-KZ"),
	0x53, 0x01, _T("km-KH"),
	0x87, 0x00, _T("rw-RW"),
	0x41, 0x01, _T("sw-KE"),
	0x57, 0x00, _T("kok-IN"),
	0x12, 0x01, _T("ko-KR"),
	0x40, 0x01, _T("ky-KG"),
	0x54, 0x00, _T("lo-LA"),
	0x26, 0x01, _T("lv-LV"),
	0x27, 0x00, _T("lt-LT"),
	0x2e, 0x02, _T("dsb-DE"),
	0x6e, 0x00, _T("lb-LU"),
	0x2f, 0x01, _T("mk-MK"),
	0x3e, 0x02, _T("ms-BN"),
	0x3e, 0x00, _T("ms-MY"),
	0x4c, 0x00, _T("ml-IN"),
	0x3a, 0x00, _T("mt-MT"),
	0x81, 0x00, _T("mi-NZ"),
	0x7a, 0x00, _T("arn-CL"),
	0x4e, 0x01, _T("mr-IN"),
	0x7c, 0x01, _T("moh-CA"),
	0x50, 0x00, _T("mn-MN"),
	0x50, 0x02, _T("mn-CN"),
	0x61, 0x01, _T("ne-NP"),
	0x14, 0x01, _T("nb-NO"),
	0x14, 0x02, _T("nn-NO"),
	0x82, 0x00, _T("oc-FR"),
	0x48, 0x01, _T("or-IN"),
	0x63, 0x00, _T("ps-AF"),
	0x29, 0x00, _T("fa-IR"),
	0x15, 0x00, _T("pl-PL"),
	0x16, 0x00, _T("pt-BR"),
	0x16, 0x02, _T("pt-PT"),
	0x46, 0x00, _T("pa-IN"),
	0x6b, 0x01, _T("quz-BO"),
	0x6b, 0x02, _T("quz-EC"),
	0x6b, 0x03, _T("quz-PE"),
	0x18, 0x00, _T("ro-RO"),
	0x17, 0x01, _T("rm-CH"),
	0x19, 0x01, _T("ru-RU"),
	0x3b, 0x09, _T("smn-FI"),
	0x3b, 0x04, _T("smj-NO"),
	0x3b, 0x05, _T("smj-SE"),
	0x3b, 0x03, _T("se-FI"),
	0x3b, 0x01, _T("se-NO"),
	0x3b, 0x02, _T("se-SE"),
	0x3b, 0x08, _T("sms-FI"),
	0x3b, 0x06, _T("sma-NO"),
	0x3b, 0x07, _T("sma-SE"),
	0x4f, 0x00, _T("sa-IN"),
	0x1a, 0x07, _T("sr-BA"),
	0x1a, 0x03, _T("sr-CS"),
	0x1a, 0x06, _T("sr-BA"),
	0x1a, 0x02, _T("sr-CS"),
	0x6c, 0x00, _T("nso-ZA"),
	0x32, 0x00, _T("tn-ZA"),
	0x5b, 0x00, _T("si-LK"),
	0x1b, 0x01, _T("sk-SK"),
	0x24, 0x00, _T("sl-SI"),
	0x0a, 0x0b, _T("es-AR"),
	0x0a, 0x0d, _T("es-CL"),
	0x0a, 0x09, _T("es-CO"),
	0x0a, 0x05, _T("es-CR"),
	0x0a, 0x07, _T("es-DO"),
	0x0a, 0x0c, _T("es-EC"),
	0x0a, 0x04, _T("es-GT"),
	0x0a, 0x02, _T("es-MX"),
	0x0a, 0x06, _T("es-PA"),
	0x0a, 0x0f, _T("es-PY"),
	0x0a, 0x0a, _T("es-PE"),
	0x0a, 0x03, _T("es-ES"),
	0x0a, 0x01, _T("es-ES"),
	0x0a, 0x0e, _T("es-UY"),
	0x0a, 0x08, _T("es-VE"),
	0x1d, 0x02, _T("sv-FI"),
	0x1d, 0x00, _T("sv-SE"),
	0x5a, 0x01, _T("syr-SY"),
	0x28, 0x00, _T("tg-TJ"),
	0x5f, 0x02, _T("tzm-DZ"),
	0x49, 0x01, _T("ta-IN"),
	0x44, 0x00, _T("tt-RU"),
	0x4a, 0x01, _T("te-IN"),
	0x1e, 0x01, _T("th-TH"),
	0x51, 0x01, _T("bo-CN"),
	0x1f, 0x01, _T("tr-TR"),
	0x42, 0x00, _T("tk-TM"),
	0x80, 0x00, _T("ug-CN"),
	0x22, 0x00, _T("uk-UA"),
	0x2e, 0x00, _T("hsb-DE"),
	0x20, 0x01, _T("ur-PK"),
	0x43, 0x02, _T("uz-UZ"),
	0x43, 0x00, _T("uz-UZ"),
	0x2a, 0x01, _T("vi-VN"),
	0x52, 0x00, _T("cy-GB"),
	0x88, 0x00, _T("wo-SN"),
	0x85, 0x00, _T("sah-RU"),
	0x78, 0x01, _T("ii-CN"),
	0x6a, 0x01, _T("yo-NG"),
	0x34, 0x00, _T("xh-ZA"),
	0x35, 0x00, _T("zu-ZA"),
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LANGID locale::GetLangID(ctstring& locale)
{
	LANGID ret = MAKELANGID(0, 0);

	for( int l = 0; l < SIZEOF(langInfos); l++ )
	{
		if( _tcsicmp(langInfos[l].locale, locale.c_str()) == 0 )
		{
			ret = MAKELANGID(langInfos[l].pid, langInfos[l].sid);
			break;
		}
	}

	return ret;
}
/*
// ----------------------------------------------------------------------------
USHORT GetSubLangID(ctstring& locale);

LANGID locale::GetLangID(ctstring& locale)
{
	USHORT pri = LANG_ENGLISH;

	switch( locale[0] )
	{
	case _T('a'):
		{
			switch( locale[1] )
			{
			case _T('f'): pri = LANG_AFRIKAANS; break;
			case _T('l'): pri = LANG_ALBANIAN;  break;
			case _T('r'): pri = LANG_ARABIC;    break;
			case _T('m'): pri = LANG_ARMENIAN;  break;
			case _T('s'): pri = LANG_ASSAMESE;  break;
			case _T('z'): pri = LANG_AZERI;     break;
			}
		}
		break;

	case _T('b'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_BASQUE;     break;
			case _T('r'): pri = LANG_BELARUSIAN; break;
			case _T('e'): pri = LANG_BENGALI;    break;
			case _T('o'): pri = LANG_BOSNIAN;    break;
			case _T('u'): pri = LANG_BULGARIAN;  break;
			}
		}
		break;

	case _T('c'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_CATALAN;  break;
			case _T('h'): pri = LANG_CHINESE;  break;
//			case _T('r'): pri = LANG_CROATIAN; break;
			case _T('z'): pri = LANG_CZECH;    break;
			}
		}
		break;

	case _T('d'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_DANISH; break;
			case _T('e'): pri = LANG_GERMAN; break;
			case _T('i'): pri = LANG_DIVEHI; break;
			}
		}
		break;

	case _T('e'):
		{
			switch( locale[1] )
			{
			case _T('n'): pri = LANG_ENGLISH;  break;
			case _T('s'): pri = LANG_ESTONIAN; break;
			}
		}
		break;

	case _T('f'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_FAEROESE; break;
			case _T('s'): pri = LANG_FARSI;    break;
			case _T('i'): pri = LANG_FINNISH;  break;
			case _T('r'): pri = LANG_FRENCH;   break;
			}
		}
		break;

	case _T('g'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_GALICIAN; break;
			case _T('e'): pri = LANG_GEORGIAN; break;
			case _T('r'): pri = LANG_GREEK;    break;
			case _T('u'): pri = LANG_GUJARATI; break;
			}
		}
		break;

	case _T('h'):
		{
			switch( locale[1] )
			{
			case _T('e'): pri = LANG_HEBREW;    break;
			case _T('i'): pri = LANG_HINDI;     break;
			case _T('u'): pri = LANG_HUNGARIAN; break;
			}
		}
		break;

	case _T('i'):
		{
			switch( locale[1] )
			{
			case _T('c'): pri = LANG_ICELANDIC;  break;
			case _T('n'): pri = LANG_INDONESIAN; break;
			case _T('t'): pri = LANG_ITALIAN;    break;
			}
		}
		break;

	case _T('j'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_JAPANESE; break;
			}
		}
		break;

	case _T('k'):
		{
			switch( locale[1] )
			{
			case _T('n'): pri = LANG_KANNADA;  break;
			case _T('m'): pri = LANG_KASHMIRI; break;
			case _T('z'): pri = LANG_KAZAK;    break;
			case _T('k'): pri = LANG_KONKANI;  break;
			case _T('o'): pri = LANG_KOREAN;   break;
			case _T('y'): pri = LANG_KYRGYZ;   break;
			}
		}
		break;

	case _T('l'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_LATVIAN;    break;
			case _T('i'): pri = LANG_LITHUANIAN; break;
			}
		}
		break;

	case _T('m'):
		{
			switch( locale[1] )
			{
			case _T('d'): pri = LANG_MACEDONIAN; break;
			case _T('a'): pri = LANG_MALAY;      break;
			case _T('l'): pri = LANG_MALAYALAM;  break;
			case _T('t'): pri = LANG_MALTESE;    break;
			case _T('p'): pri = LANG_MANIPURI;   break;
			case _T('o'): pri = LANG_MAORI;      break;
			case _T('r'): pri = LANG_MARATHI;    break;
			case _T('g'): pri = LANG_MONGOLIAN;  break;
			}
		}
		break;

	case _T('n'):
		{
			switch( locale[1] )
			{
			case _T('l'): pri = LANG_DUTCH;     break;
			case _T('p'): pri = LANG_NEPALI;    break;
			case _T('w'): pri = LANG_NORWEGIAN; break;
			}
		}
		break;

	case _T('o'):
		{
			switch( locale[1] )
			{
			case _T('y'): pri = LANG_ORIYA; break;
			}
		}
		break;

	case _T('p'):
		{
			switch( locale[1] )
			{
			case _T('o'): pri = LANG_POLISH;     break;
			case _T('g'): pri = LANG_PORTUGUESE; break;
			case _T('j'): pri = LANG_PUNJABI;    break;
			}
		}
		break;

	case _T('q'):
		{
			switch( locale[1] )
			{
			case _T('u'): pri = LANG_QUECHUA; break;
			}
		}
		break;

	case _T('r'):
		{
			switch( locale[1] )
			{
			case _T('o'): pri = LANG_ROMANIAN; break;
			case _T('u'): pri = LANG_RUSSIAN;  break;
			}
		}
		break;

	case _T('s'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_SAMI;      break;
			case _T('s'): pri = LANG_SANSKRIT;  break;
//			case _T('b'): pri = LANG_SERBIAN;   break;
			case _T('n'): pri = LANG_SINDHI;    break;
			case _T('l'): pri = LANG_SLOVAK;    break;
			case _T('v'): pri = LANG_SLOVENIAN; break;
			case _T('o'): pri = LANG_SOTHO;     break;
			case _T('p'): pri = LANG_SPANISH;   break;
			case _T('h'): pri = LANG_SWAHILI;   break;
			case _T('w'): pri = LANG_SWEDISH;   break;
			case _T('y'): pri = LANG_SYRIAC;    break;
			}
		}
		break;

	case _T('t'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_TAMIL;   break;
			case _T('t'): pri = LANG_TATAR;   break;
			case _T('e'): pri = LANG_TELUGU;  break;
			case _T('h'): pri = LANG_THAI;    break;
			case _T('s'): pri = LANG_TSWANA;  break;
			case _T('u'): pri = LANG_TURKISH; break;
			}
		}
		break;

	case _T('u'):
		{
			switch( locale[1] )
			{
			case _T('k'): pri = LANG_UKRAINIAN; break;
			case _T('r'): pri = LANG_URDU;      break;
			case _T('z'): pri = LANG_UZBEK;     break;
			}
		}
		break;

	case _T('v'):
		{
			switch( locale[1] )
			{
			case _T('i'): pri = LANG_VIETNAMESE; break;
			}
		}
		break;

	case _T('w'):
		{
			switch( locale[1] )
			{
			case _T('e'): pri = LANG_WELSH; break;
			}
		}
		break;

	case _T('x'):
		{
			switch( locale[1] )
			{
			case _T('h'): pri = LANG_XHOSA; break;
			}
		}
		break;

//	case _T('y'):
//		{
//			switch( locale[1] )
//			{
//			}
//		}
//		break;

	case _T('z'):
		{
			switch( locale[1] )
			{
			case _T('u'): pri = LANG_ZULU; break;
			}
		}
	}

	USHORT sub = GetSubLangID(locale);

	return MAKELANGID(pri, sub);
}

// ----------------------------------------------------------------------------
USHORT locale::GetSubLangID(ctstring& locale)
{
	USHORT   ret  = SUBLANG_NEUTRAL;
	tstring  pri  = locale.substr(0, 2);
	tstring  sub  = locale.substr(3, 2);
	LPCTSTR* txts = NULL;
	USHORT*  ids  = NULL;
	int      num  = 0;

	if( pri == _T("ar") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("AL"), _T("BA"), _T("EG"), _T("IR"), _T("JO"), _T("KU"), _T("LE"), _T("LI"),
			_T("MO"), _T("OM"), _T("QA"), _T("SA"), _T("SY"), _T("TU"), _T("UA"), _T("YE")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_ARABIC_ALGERIA,
			SUBLANG_ARABIC_BAHRAIN,
			SUBLANG_ARABIC_EGYPT,
			SUBLANG_ARABIC_IRAQ,
			SUBLANG_ARABIC_JORDAN,
			SUBLANG_ARABIC_KUWAIT,
			SUBLANG_ARABIC_LEBANON,
			SUBLANG_ARABIC_LIBYA,
			SUBLANG_ARABIC_MOROCCO,
			SUBLANG_ARABIC_OMAN,
			SUBLANG_ARABIC_QATAR,
			SUBLANG_ARABIC_SAUDI_ARABIA,
			SUBLANG_ARABIC_SYRIA,
			SUBLANG_ARABIC_TUNISIA,
			SUBLANG_ARABIC_UAE,
			SUBLANG_ARABIC_YEMEN
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("az") )
	{
		static LPCTSTR subTxts[] = { _T("CY"), _T("LA") };
		static USHORT  subIDs [] = { SUBLANG_AZERI_CYRILLIC, SUBLANG_AZERI_LATIN };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("ch") )
	{
		static LPCTSTR subTxts[] = { _T("HK"), _T("MA"), _T("SI"), _T("SP"), _T("TR") };
		static USHORT  subIDs [] =
		{
			SUBLANG_CHINESE_HONGKONG,
			SUBLANG_CHINESE_MACAU,
			SUBLANG_CHINESE_SIMPLIFIED,
			SUBLANG_CHINESE_SINGAPORE,
			SUBLANG_CHINESE_TRADITIONAL
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("de") )
	{
		static LPCTSTR subTxts[] = { _T("AU"), _T("DE"), _T("LI"), _T("LU"), _T("SW") };
		static USHORT  subIDs [] =
		{
			SUBLANG_GERMAN_AUSTRIAN,
			SUBLANG_GERMAN,
			SUBLANG_GERMAN_LIECHTENSTEIN,
			SUBLANG_GERMAN_LUXEMBOURG,
			SUBLANG_GERMAN_SWISS
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("en") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("AU"), _T("BE"), _T("CA"), _T("CR"), _T("EI"), _T("JA"), _T("NZ"), _T("PH"),
			_T("SA"), _T("TR"), _T("UK"), _T("US"), _T("ZI")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_ENGLISH_AUS,
			SUBLANG_ENGLISH_BELIZE,
			SUBLANG_ENGLISH_CAN,
			SUBLANG_ENGLISH_CARIBBEAN,
			SUBLANG_ENGLISH_EIRE,
			SUBLANG_ENGLISH_JAMAICA,
			SUBLANG_ENGLISH_NZ,
			SUBLANG_ENGLISH_PHILIPPINES,
			SUBLANG_ENGLISH_SOUTH_AFRICA,
			SUBLANG_ENGLISH_TRINIDAD,
			SUBLANG_ENGLISH_UK,
			SUBLANG_ENGLISH_US,
			SUBLANG_ENGLISH_ZIMBABWE
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("fr") )
	{
		static LPCTSTR subTxts[] = { _T("FR"), _T("BE"), _T("CA"), _T("SW"), _T("LU"), _T("MO") };
		static USHORT  subIDs [] =
		{
			SUBLANG_FRENCH,
			SUBLANG_FRENCH_BELGIAN,
			SUBLANG_FRENCH_CANADIAN,
			SUBLANG_FRENCH_SWISS,
			SUBLANG_FRENCH_LUXEMBOURG,
			SUBLANG_FRENCH_MONACO
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("it") )
	{
		static LPCTSTR subTxts[] = { _T("IT"), _T("SW") };
		static USHORT  subIDs [] = { SUBLANG_ITALIAN, SUBLANG_ITALIAN_SWISS };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("nl") )
	{
		static LPCTSTR subTxts[] = { _T("NL"), _T("DB") };
		static USHORT  subIDs [] = { SUBLANG_DUTCH, SUBLANG_DUTCH_BELGIAN };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("sp") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("SP"), _T("MX"), _T("MO"), _T("GU"), _T("CR"), _T("PA"), _T("DR"), _T("VE"),
			_T("CO"), _T("PE"), _T("AR"), _T("CH"), _T("UR"), _T("PG"), _T("BO"), _T("ES"),
			_T("HO"), _T("NI"), _T("PR")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_SPANISH,
			SUBLANG_SPANISH_MEXICAN,
			SUBLANG_SPANISH_MODERN,
			SUBLANG_SPANISH_GUATEMALA,
			SUBLANG_SPANISH_COSTA_RICA,
			SUBLANG_SPANISH_PANAMA,
			SUBLANG_SPANISH_DOMINICAN_REPUBLIC,
			SUBLANG_SPANISH_VENEZUELA,
			SUBLANG_SPANISH_COLOMBIA,
			SUBLANG_SPANISH_PERU,
			SUBLANG_SPANISH_ARGENTINA,
			SUBLANG_SPANISH_CHILE,
			SUBLANG_SPANISH_URUGUAY,
			SUBLANG_SPANISH_PARAGUAY,
			SUBLANG_SPANISH_BOLIVIA,
			SUBLANG_SPANISH_EL_SALVADOR,
			SUBLANG_SPANISH_HONDURAS,
			SUBLANG_SPANISH_NICARAGUA,
			SUBLANG_SPANISH_PUERTO_RICO
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}

	for( int i = 0; i < num; i++ )
	{
		if( sub == txts[i] )
		{
			ret =  ids [i];
			break;
		}
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring locale::GetLanguage(bool english, bool localized, bool native)
{
	return GetLanguage(LOCALE_USER_DEFAULT, english, localized, native);
}

// ----------------------------------------------------------------------------
tstring locale::GetLanguage(LANGID langID, bool english, bool localized, bool native)
{
	tstring ret;
	LCID    lcid = MAKELCID(langID, SORT_DEFAULT);

	if( english )
		ret += GetInfo(LOCALE_SENGLANGUAGE, lcid);

	if( localized )
	{
		bool bracket = !ret.empty();
		if(  bracket )
			 ret += _T(" (");
		ret      +=  GetInfo(LOCALE_SLANGUAGE, lcid);
		if(  bracket )
			 ret += _T(") ");
	}

	if( native )
	{
		bool bracket = !ret.empty();
		if(  bracket )
			 ret += _T(" (");
		ret      +=  GetInfo(LOCALE_SNATIVELANGNAME, lcid);
		if(  bracket )
			 ret += _T(") ");
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring locale::GetLocale()
{
	return GetLocale(GetUserDefaultLangID());
}

// ----------------------------------------------------------------------------
tstring locale::GetLocale(LANGID langID)
{
	tstring ps     = GetInfo(LOCALE_SISO639LANGNAME,  MAKELCID(langID, SORT_DEFAULT));
	tstring ss     = GetInfo(LOCALE_SISO3166CTRYNAME, MAKELCID(langID, SORT_DEFAULT));
	tstring locale = ps + _T("-") + ss;
	return  locale;
}
/*
// ----------------------------------------------------------------------------
tstring GetSubLocale(LANGID langID);

tstring locale::GetLocale(LANGID langID)
{
	LPTSTR  ps;
	tstring ss;

	switch( PRIMARYLANGID(langID) )
	{
	case LANG_AFRIKAANS:  ps = _T("af"); ss = _T("AF"); break;
	case LANG_ALBANIAN:   ps = _T("al"); ss = _T("AL"); break;
	case LANG_ARABIC:     ps = _T("ar"); ss =  GetSubLocale(langID); break;
	case LANG_ARMENIAN:   ps = _T("am"); ss = _T("AM"); break;
	case LANG_ASSAMESE:   ps = _T("as"); ss = _T("AS"); break;
	case LANG_AZERI:      ps = _T("az"); ss =  GetSubLocale(langID); break;
	case LANG_BASQUE:     ps = _T("ba"); ss = _T("BA"); break;
	case LANG_BELARUSIAN: ps = _T("br"); ss = _T("BR"); break;
	case LANG_BENGALI:    ps = _T("be"); ss = _T("BE"); break;
	case LANG_BOSNIAN:    ps = _T("bo"); ss = _T("BO"); break;
	case LANG_BULGARIAN:  ps = _T("bu"); ss = _T("BU"); break;
	case LANG_CATALAN:    ps = _T("ca"); ss = _T("CA"); break;
	case LANG_CHINESE:    ps = _T("ch"); ss =  GetSubLocale(langID); break;
//	case LANG_CROATIAN:   ps = _T("cr"); ss = _T("CR"); break;
	case LANG_CZECH:      ps = _T("cz"); ss = _T("CZ"); break;
	case LANG_DANISH:     ps = _T("da"); ss = _T("DA"); break;
	case LANG_DIVEHI:     ps = _T("di"); ss = _T("DI"); break;
//	case LANG_DUTCH:      ps = _T("du"); ss =  GetSubLocale(langID); break;
	case LANG_DUTCH:      ps = _T("nl"); ss =  GetSubLocale(langID); break;
	case LANG_ENGLISH:    ps = _T("en"); ss =  GetSubLocale(langID); break;
	case LANG_ESTONIAN:   ps = _T("es"); ss = _T("ES"); break;
	case LANG_FAEROESE:   ps = _T("fa"); ss = _T("FA"); break;
	case LANG_FARSI:      ps = _T("fs"); ss = _T("FS"); break;
	case LANG_FINNISH:    ps = _T("fi"); ss = _T("FI"); break;
	case LANG_FRENCH:     ps = _T("fr"); ss =  GetSubLocale(langID); break;
	case LANG_GALICIAN:   ps = _T("ga"); ss = _T("GA"); break;
	case LANG_GEORGIAN:   ps = _T("ge"); ss = _T("GE"); break;
	case LANG_GERMAN:     ps = _T("de"); ss =  GetSubLocale(langID); break;
	case LANG_GREEK:      ps = _T("gr"); ss = _T("GR"); break;
	case LANG_GUJARATI:   ps = _T("gu"); ss = _T("GU"); break;
	case LANG_HEBREW:     ps = _T("he"); ss = _T("HE"); break;
	case LANG_HINDI:      ps = _T("hi"); ss = _T("HI"); break;
	case LANG_HUNGARIAN:  ps = _T("hu"); ss = _T("HU"); break;
	case LANG_ICELANDIC:  ps = _T("ic"); ss = _T("IC"); break;
	case LANG_INDONESIAN: ps = _T("in"); ss = _T("IN"); break;
	case LANG_ITALIAN:    ps = _T("it"); ss =  GetSubLocale(langID); break;
	case LANG_JAPANESE:   ps = _T("ja"); ss = _T("JA"); break;
	case LANG_KANNADA:    ps = _T("kn"); ss = _T("KN"); break;
	case LANG_KASHMIRI:   ps = _T("km"); ss = _T("KM"); break;
	case LANG_KAZAK:      ps = _T("kz"); ss = _T("KZ"); break;
	case LANG_KONKANI:    ps = _T("kk"); ss = _T("KK"); break;
	case LANG_KOREAN:     ps = _T("ko"); ss = _T("KO"); break;
	case LANG_KYRGYZ:     ps = _T("ky"); ss = _T("KY"); break;
	case LANG_LATVIAN:    ps = _T("la"); ss = _T("LA"); break;
	case LANG_LITHUANIAN: ps = _T("li"); ss = _T("LI"); break;
	case LANG_MACEDONIAN: ps = _T("md"); ss = _T("MD"); break;
	case LANG_MALAY:      ps = _T("ma"); ss = _T("MA"); break;
	case LANG_MALAYALAM:  ps = _T("ml"); ss = _T("ML"); break;
	case LANG_MALTESE:    ps = _T("mt"); ss = _T("MT"); break;
	case LANG_MANIPURI:   ps = _T("mp"); ss = _T("MP"); break;
	case LANG_MAORI:      ps = _T("mo"); ss = _T("MO"); break;
	case LANG_MARATHI:    ps = _T("mr"); ss = _T("MR"); break;
	case LANG_MONGOLIAN:  ps = _T("mg"); ss = _T("MG"); break;
	case LANG_NEPALI:     ps = _T("np"); ss = _T("NP"); break;
	case LANG_NORWEGIAN:  ps = _T("nw"); ss = _T("NW"); break;
	case LANG_ORIYA:      ps = _T("oy"); ss = _T("OY"); break;
	case LANG_POLISH:     ps = _T("po"); ss = _T("PO"); break;
	case LANG_PORTUGUESE: ps = _T("pg"); ss = _T("PG"); break;
	case LANG_PUNJABI:    ps = _T("pj"); ss = _T("PJ"); break;
	case LANG_QUECHUA:    ps = _T("qu"); ss = _T("QU"); break;
	case LANG_ROMANIAN:   ps = _T("ro"); ss = _T("RO"); break;
	case LANG_RUSSIAN:    ps = _T("ru"); ss = _T("RU"); break;
	case LANG_SAMI:       ps = _T("sa"); ss = _T("SA"); break;
	case LANG_SANSKRIT:   ps = _T("ss"); ss = _T("SS"); break;
//	case LANG_SERBIAN:    ps = _T("sb"); ss = _T("SB"); break;
	case LANG_SINDHI:     ps = _T("sn"); ss = _T("SN"); break;
	case LANG_SLOVAK:     ps = _T("sl"); ss = _T("SL"); break;
	case LANG_SLOVENIAN:  ps = _T("sv"); ss = _T("SV"); break;
	case LANG_SOTHO:      ps = _T("so"); ss = _T("SO"); break;
	case LANG_SPANISH:    ps = _T("sp"); ss = _T("SP"); break;
	case LANG_SWAHILI:    ps = _T("sh"); ss = _T("SH"); break;
	case LANG_SWEDISH:    ps = _T("sw"); ss = _T("SW"); break;
	case LANG_SYRIAC:     ps = _T("sy"); ss = _T("SY"); break;
	case LANG_TAMIL:      ps = _T("ta"); ss = _T("TA"); break;
	case LANG_TATAR:      ps = _T("tt"); ss = _T("TT"); break;
	case LANG_TELUGU:     ps = _T("te"); ss = _T("TE"); break;
	case LANG_THAI:       ps = _T("th"); ss = _T("TH"); break;
	case LANG_TSWANA:     ps = _T("ts"); ss = _T("TS"); break;
	case LANG_TURKISH:    ps = _T("tu"); ss = _T("TU"); break;
	case LANG_UKRAINIAN:  ps = _T("uk"); ss = _T("UK"); break;
	case LANG_URDU:       ps = _T("ur"); ss = _T("UR"); break;
	case LANG_UZBEK:      ps = _T("uz"); ss = _T("UZ"); break;
	case LANG_VIETNAMESE: ps = _T("vi"); ss = _T("VI"); break;
	case LANG_WELSH:      ps = _T("we"); ss = _T("WE"); break;
	case LANG_XHOSA:      ps = _T("xh"); ss = _T("XH"); break;
	case LANG_ZULU:       ps = _T("zu"); ss = _T("ZU"); break;

	default:
		ps = _T("en"); ss = _T("US"); break;
	}

	tstring locale = tstring(ps) + _T("-") + ss;
	return  locale;
}

// ----------------------------------------------------------------------------
tstring locale::GetSubLocale(LANGID langID)
{
	LPTSTR ss;

	switch( PRIMARYLANGID(langID) )
	{
	case LANG_ARABIC:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ARABIC_ALGERIA:             ss = _T("AL"); break;
		case SUBLANG_ARABIC_BAHRAIN:             ss = _T("BA"); break;
		case SUBLANG_ARABIC_EGYPT:               ss = _T("EG"); break;
		case SUBLANG_ARABIC_IRAQ:                ss = _T("IR"); break;
		case SUBLANG_ARABIC_JORDAN:              ss = _T("JO"); break;
		case SUBLANG_ARABIC_KUWAIT:              ss = _T("KU"); break;
		case SUBLANG_ARABIC_LEBANON:             ss = _T("LE"); break;
		case SUBLANG_ARABIC_LIBYA:               ss = _T("LI"); break;
		case SUBLANG_ARABIC_MOROCCO:             ss = _T("MO"); break;
		case SUBLANG_ARABIC_OMAN:                ss = _T("OM"); break;
		case SUBLANG_ARABIC_QATAR:               ss = _T("QA"); break;
		case SUBLANG_ARABIC_SAUDI_ARABIA:        ss = _T("SA"); break;
		case SUBLANG_ARABIC_SYRIA:               ss = _T("SY"); break;
		case SUBLANG_ARABIC_TUNISIA:             ss = _T("TU"); break;
		case SUBLANG_ARABIC_UAE:                 ss = _T("UA"); break;
		case SUBLANG_ARABIC_YEMEN:               ss = _T("YE"); break;
		default:                                 ss = _T("AR"); break;
		}
		break;

	case LANG_AZERI:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_AZERI_CYRILLIC:             ss = _T("CY"); break;
		case SUBLANG_AZERI_LATIN:                ss = _T("LA"); break;
		default:                                 ss = _T("AZ"); break;
		}
		break;

	case LANG_CHINESE:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_CHINESE_HONGKONG:           ss = _T("HK"); break;
		case SUBLANG_CHINESE_MACAU:              ss = _T("MA"); break;
		case SUBLANG_CHINESE_SIMPLIFIED:         ss = _T("SI"); break;
		case SUBLANG_CHINESE_SINGAPORE:          ss = _T("SP"); break;
		case SUBLANG_CHINESE_TRADITIONAL:        ss = _T("TR"); break;
		default:                                 ss = _T("CH"); break;
		}
		break;

	case LANG_DUTCH:
		switch( SUBLANGID(langID) )
		{
//		case SUBLANG_DUTCH:                      ss = _T("DU"); break;
		case SUBLANG_DUTCH:                      ss = _T("NL"); break;
		case SUBLANG_DUTCH_BELGIAN:              ss = _T("DB"); break;
//		default:                                 ss = _T("DU"); break;
		default:                                 ss = _T("NL"); break;
		}
		break;

	case LANG_ENGLISH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ENGLISH_AUS:                ss = _T("AU"); break;
		case SUBLANG_ENGLISH_BELIZE:             ss = _T("BE"); break;
		case SUBLANG_ENGLISH_CAN:                ss = _T("CA"); break;
		case SUBLANG_ENGLISH_CARIBBEAN:          ss = _T("CR"); break;
		case SUBLANG_ENGLISH_EIRE:               ss = _T("EI"); break;
		case SUBLANG_ENGLISH_JAMAICA:            ss = _T("JA"); break;
		case SUBLANG_ENGLISH_NZ:                 ss = _T("NZ"); break;
		case SUBLANG_ENGLISH_PHILIPPINES:        ss = _T("PH"); break;
		case SUBLANG_ENGLISH_SOUTH_AFRICA:       ss = _T("SA"); break;
		case SUBLANG_ENGLISH_TRINIDAD:           ss = _T("TR"); break;
		case SUBLANG_ENGLISH_UK:                 ss = _T("UK"); break;
		case SUBLANG_ENGLISH_US:                 ss = _T("US"); break;
		case SUBLANG_ENGLISH_ZIMBABWE:           ss = _T("ZI"); break;
		default:                                 ss = _T("US"); break;
		}
		break;

	case LANG_FRENCH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_FRENCH:                     ss = _T("FR"); break;
		case SUBLANG_FRENCH_BELGIAN:             ss = _T("BE"); break;
		case SUBLANG_FRENCH_CANADIAN:            ss = _T("CA"); break;
		case SUBLANG_FRENCH_SWISS:               ss = _T("SW"); break;
		case SUBLANG_FRENCH_LUXEMBOURG:          ss = _T("LU"); break;
		case SUBLANG_FRENCH_MONACO:              ss = _T("MO"); break;
		default:                                 ss = _T("FR"); break;
		}
		break;

	case LANG_GERMAN:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_GERMAN_AUSTRIAN:            ss = _T("AU"); break;
		case SUBLANG_GERMAN:                     ss = _T("DE"); break;
		case SUBLANG_GERMAN_LIECHTENSTEIN:       ss = _T("LI"); break;
		case SUBLANG_GERMAN_LUXEMBOURG:          ss = _T("LU"); break;
		case SUBLANG_GERMAN_SWISS:               ss = _T("SW"); break;
		default:                                 ss = _T("DE"); break;
		}
		break;

	case LANG_ITALIAN:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ITALIAN:                    ss = _T("IT"); break;
		case SUBLANG_ITALIAN_SWISS:              ss = _T("SW"); break;
		default:                                 ss = _T("IT"); break;
		}
		break;

	case LANG_SPANISH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_SPANISH:                    ss = _T("SP"); break;
		case SUBLANG_SPANISH_MEXICAN:            ss = _T("MX"); break;
		case SUBLANG_SPANISH_MODERN:             ss = _T("MO"); break;
		case SUBLANG_SPANISH_GUATEMALA:          ss = _T("GU"); break;
		case SUBLANG_SPANISH_COSTA_RICA:         ss = _T("CR"); break;
		case SUBLANG_SPANISH_PANAMA:             ss = _T("PA"); break;
		case SUBLANG_SPANISH_DOMINICAN_REPUBLIC: ss = _T("DR"); break;
		case SUBLANG_SPANISH_VENEZUELA:          ss = _T("VE"); break;
		case SUBLANG_SPANISH_COLOMBIA:           ss = _T("CO"); break;
		case SUBLANG_SPANISH_PERU:               ss = _T("PE"); break;
		case SUBLANG_SPANISH_ARGENTINA:          ss = _T("AR"); break;
		case SUBLANG_SPANISH_CHILE:              ss = _T("CH"); break;
		case SUBLANG_SPANISH_URUGUAY:            ss = _T("UR"); break;
		case SUBLANG_SPANISH_PARAGUAY:           ss = _T("PG"); break;
		case SUBLANG_SPANISH_BOLIVIA:            ss = _T("BO"); break;
		case SUBLANG_SPANISH_EL_SALVADOR:        ss = _T("ES"); break;
		case SUBLANG_SPANISH_HONDURAS:           ss = _T("HO"); break;
		case SUBLANG_SPANISH_NICARAGUA:          ss = _T("NI"); break;
		case SUBLANG_SPANISH_PUERTO_RICO:        ss = _T("PR"); break;
		default:                                 ss = _T("SP"); break;
		}
		break;

	default:
		ss = _T("US"); break;
	}

	return tstring(ss);
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring locale::GetCfg()
{
	tstring cfg = GetLocale() + _T(".cfg");
	return  cfg;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring locale::GetInfo(LCTYPE type, LCID lcid)
{
	int    size = GetLocaleInfo(lcid, type, NULL, 0);
	if(   !size ) return _T("");
	TCHAR* info = new tchar[size+1];

	GetLocaleInfo(lcid, type, info, size);

	tstring retn = info;

	delete [] info;

	return  retn;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring locale::GetLocaleStrings()
{
	langInfo lang;
	tstring  name, ret;
	tchar    buff[1024];
	size_t   maxloc = 0, maxnam = 0;
	size_t   n = 0;

	std::vector<langInfo> locales;

	for( size_t p = 0; p < 256; p++ )
	{
		for( size_t s = 0; s < 16; s++ )
		{
			lang.locale = GetLocaleTest(MAKELANGID(p, s));

			if( lang.locale.size() )
			{
				lang.name = GetLanguage(MAKELANGID(p, s));

				if( lang.name.size() )
				{
					lang.pid = p;
					lang.sid = s;
					locales.push_back(lang);
				}
			}
		}
	}

	std::vector<langInfo>::iterator begIt, endIt, it;

	begIt = locales.begin();
	endIt = locales.end  ();

			std::sort  (begIt, endIt);
	endIt = std::unique(begIt, endIt);

	n = locales.size();

	for( it = begIt; it != endIt; ++it )
	{
		if( maxloc < it->locale.size() )
			maxloc = it->locale.size();
	}

	for( it = begIt; it != endIt; ++it )
	{
		if( maxnam < it->name.size() )
			maxnam = it->name.size();
	}

	maxloc++;
	maxnam++;

	for( it = begIt; it != endIt; ++it )
	{
		name = it->name + _T(":");
//		_stprintf(buff, _T("%-*.*s\t%-*.*s"),
//				  maxnam, maxnam, name.c_str(),
//				  maxloc, maxloc, it->locale.c_str());
		_stprintf(buff, _T("\t0x%2.2x, 0x%2.2x, _T(\"%s\"),"),
				  it->pid, it->sid, it->locale.c_str());
		ret +=    buff;
		ret += _T("\n");
	}

	return ret;
}*/
