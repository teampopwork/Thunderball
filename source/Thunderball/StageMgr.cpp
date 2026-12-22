#include "StageMgr.h"

#include "ConfigParser.h"
#include "PlayerInfo.h"
#include "ThunderballApp.h"

using namespace Sexy;

// FUNCTION: POPCAPGAME1 0x00441fd0
LevelInfo::LevelInfo()
{
}

// SYNTHETIC: POPCAPGAME1 0x00442f00
// Sexy::LevelInfo::`scalar deleting destructor'

// FUNCTION: POPCAPGAME1 0x00442020
LevelInfo::~LevelInfo()
{
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// FUNCTION: POPCAPGAME1 0x0044b6b0
// Sexy::StoryData::StoryData

// TEMPLATE: POPCAPGAME1 0x0044a860
// std::_Destroy_range<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >(class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> *, class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> *, class std::allocator<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>>> &, struct std::_Nonscalar_ptr_iterator_tag)

// FUNCTION: POPCAPGAME1 0x0045f810
// Sexy::StoryData::~StoryData

// FUNCTION: POPCAPGAME1 0x00461a00
StageInfo::StageInfo()
{
}

// SYNTHETIC: POPCAPGAME1 0x00464d90
// Sexy::StageInfo::`scalar deleting destructor'

// FUNCTION: POPCAPGAME1 0x00461a70
StageInfo::~StageInfo()
{
}

// FUNCTION: POPCAPGAME1 0x0043d7d0
LevelInfo* StageInfo::GetLevelInfo(int param_1)
{
	if (param_1 < 0 || param_1 >= (int) mUnk0x5c.size()) {
		return NULL;
	}
	else {
		return mUnk0x5c[param_1].get();
	}
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// TEMPLATE: POPCAPGAME1 0x004dc870
// std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const,bool> >,0> >::_Buynode(void)

// FUNCTION: POPCAPGAME1 0x00461940
StageMgr::StageMgr(ThunderballApp* theApp)
{
	mApp = theApp;
}

// SYNTHETIC: POPCAPGAME1 0x004619d0
// Sexy::StageMgr::`scalar deleting destructor'

// TEMPLATE: POPCAPGAME1 0x00445d70
//  std::_Destroy_range<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >

// TEMPLATE: POPCAPGAME1 0x0044c820
// std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Sexy::SmartPtr<Sexy::LevelInfo>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> > >,1> >::erase(class std::_Tree<class std::_Tmap_traits<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>>, class Sexy::SmartPtr<class Sexy::LevelInfo>, struct std::less<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>>>, class std::allocator<struct std::pair<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> const, class Sexy::SmartPtr<class Sexy::LevelInfo>>>, 1>>::iterator, class std::_Tree<class std::_Tmap_traits<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>>, class Sexy::SmartPtr<class Sexy::LevelInfo>, struct std::less<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>>>, class std::allocator<struct std::pair<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> const, class Sexy::SmartPtr<class Sexy::LevelInfo>>>, 1>>::iterator)

// FUNCTION: POPCAPGAME1 0x0045f380
StageMgr::~StageMgr()
{
}

// TEMPLATE: POPCAPGAME1 0x00449450
// std::vector<Sexy::SmartPtr<Sexy::Line>,std::allocator<Sexy::SmartPtr<Sexy::Line> > >::erase

// TEMPLATE: POPCAPGAME1 0x0047a240
// std::_Copy_opt<Sexy::SmartPtr<Sexy::Line> *,Sexy::SmartPtr<Sexy::Line> *,std::forward_iterator_tag>

// TEMPLATE: POPCAPGAME1 0x004494d0
// std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Sexy::SmartPtr<Sexy::LevelInfo>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> > >,1> >::_Erase

// TEMPLATE: POPCAPGAME1 0x00440a20
// std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> >::~pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> >

// FUNCTION: POPCAPGAME1 0x0045f460
void StageMgr::Clear()
{
	mUnk0x8 = 0;
	mUnk0xc.clear();
	mUnk0x1c.clear();
	mUnk0x2c.clear();
}

// TEMPLATE: POPCAPGAME1 0x004422a0
// std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Sexy::SmartPtr<Sexy::LevelInfo>,Sexy::StringLessNoCase,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> > >,1> >::find

// TEMPLATE: POPCAPGAME1 0x0043f310
// std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,Sexy::SmartPtr<Sexy::LevelInfo>,Sexy::StringLessNoCase,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,Sexy::SmartPtr<Sexy::LevelInfo> > >,1> >::_Lbound

// FUNCTION: POPCAPGAME1 0x00442ff0
LevelInfo* StageMgr::GetLevelInfoByName(const std::string& theName)
{
	std::multimap<std::string, SmartPtr<LevelInfo>, StringLessNoCase>::iterator it = mUnk0x1c.find(theName);
	if (it == mUnk0x1c.end()) {
		return NULL;
	}
	else {
		return it->second.get();
	}
}

// FUNCTION: POPCAPGAME1 0x0043d870
int StageMgr::GetNumStages()
{
	return (int) mUnk0xc.size();
}

// STUB: POPCAPGAME1 0x00459060
void StageMgr::GetRandomLevel(
	int param_1,
	int param_2,
	int* param_3,
	int* param_4,
	bool param_5,
	int param_6,
	bool param_7
)
{
	printf("StageMgr::GetRandomLevel stub called\n");
}

// FUNCTION: POPCAPGAME1 0x004592b0
void StageMgr::GetRandomLevel(PlayerInfo* param_1, int* param_2, int* param_3, bool param_4, int param_5, bool param_6)
{
	GetRandomLevel(param_1->mUnk0x28, param_1->mUnk0x2c, param_2, param_3, param_4, param_5, true);
}

// FUNCTION: POPCAPGAME1 0x004592e0
LevelInfo* StageMgr::GetRandomLevel(PlayerInfo* param_1, bool param_2, int param_3)
{
	int stageNum = -1;
	int levelNum = -1;
	GetRandomLevel(param_1, &stageNum, &levelNum, param_2, param_3, true);
	StageInfo* stage = GetStageInfo(stageNum);
	if (stage == NULL) {
		return NULL;
	}
	else {
		return stage->GetLevelInfo(levelNum);
	}
}

// FUNCTION: POPCAPGAME1 0x0043d820
StageInfo* StageMgr::GetStageInfo(int param_1)
{
	if (0 <= param_1 && param_1 < (int) mUnk0xc.size()) {
		return mUnk0xc[param_1].get();
	}
	else {
		return NULL;
	}
}

// FUNCTION: POPCAPGAME1 0x00442f30
const std::string& StageMgr::GetTip(unsigned long param_1)
{
	if (mUnk0x2c.empty()) {
		static std::string anEmptyTip;
		return anEmptyTip;
	}

	return mUnk0x2c[param_1 % mUnk0x2c.size()];
}

// FUNCTION: POPCAPGAME1 0x00468830
void StageMgr::Load(char* param_1)
{
	if (param_1 != NULL) {
		std::string path = param_1;
		ReadConfig(path);
	}
	else {
		std::string path = "levels/stages.cfg";
		ReadConfig(path);
	}
}

// FUNCTION: POPCAPGAME1 0x00437620
void StageMgr::MarkLastUseTime(LevelInfo* param_1)
{
	param_1->mUnk0x8 = ++mUnk0x8;
}

// FUNCTION: POPCAPGAME1 0x004685f0
void StageMgr::ReadConfig(std::string& pathString)
{
	Clear();

	ConfigParser parser(true);
	try {
		parser.Open(pathString, true);

		bool inStageGroup = false;

		while (parser.ReadNext()) {
			if (parser.mUnk0x9c == 1) {
				if (parser.GroupTypeIs("Stage", true)) {
					inStageGroup = true;

					SmartPtr<StageInfo> stageInfo = new StageInfo();

					mUnk0xc.push_back(stageInfo);
				}
				else {
					parser.ErrorUnexpectedGroupType();
				}
			}
			else if (parser.mUnk0x9c != 2) {
				inStageGroup = false;
			}
			else if (inStageGroup) {
				ReadStageConfig(&parser, mUnk0xc.back());
			}
			else {
				ReadKeyVal(&parser);
			}
		}
	}
	catch (ConfigParserException& e) {
		if (GetThunderballApp() != NULL) {
			GetThunderballApp()->Popup("Stage error: " + parser.GetError());
		}
		Clear();
	}
}

// FUNCTION: POPCAPGAME1 0x00468300
void StageMgr::ReadKeyVal(ConfigParser* theConfigParser)
{
	StringParser* aStringParser = theConfigParser->GetValParser();
	if (stricmp(theConfigParser->mUnk0x64.c_str(), "ExcludeRandStages") == 0) {
		if (aStringParser->mUnk0x4 < aStringParser->mUnk0x8) {
			do {
				int anInt = aStringParser->ReadInt() - 1;
				StageInfo* aStageInfo = GetStageInfo(anInt);
				if (aStageInfo == NULL) {
					theConfigParser->Error(StrFormat("Stage not found: %d", anInt), false, true);
				}

				for (int i = 0; i < aStageInfo->mUnk0x5c.size(); i++) {
					aStageInfo->mUnk0x5c[i]->mUnk0x84 = true;
				}
			} while (aStringParser->CheckNextChar(',') && aStringParser->mUnk0x4 < aStringParser->mUnk0x8);
		}
	}
	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "IncludeRandStages") == 0) {
		if (aStringParser->mUnk0x4 < aStringParser->mUnk0x8) {
			do {
				int anInt = aStringParser->ReadInt() - 1;
				StageInfo* aStageInfo = GetStageInfo(anInt);
				if (aStageInfo == NULL) {
					theConfigParser->Error(StrFormat("Stage not found: %d", anInt), false, true);
				}

				for (int i = 0; i < aStageInfo->mUnk0x5c.size(); i++) {
					aStageInfo->mUnk0x5c[i]->mUnk0x84 = false;
				}
			} while (aStringParser->CheckNextChar(',') && aStringParser->mUnk0x4 < aStringParser->mUnk0x8);
		}
	}

	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "ExcludeRandLevels") == 0 || stricmp(theConfigParser->mUnk0x64.c_str(), "IncludeRandLevels") == 0) {
		bool local_31 = stricmp(theConfigParser->mUnk0x64.c_str(), "ExcludeRandLevels") == 0;
		while (aStringParser->mUnk0x4 < aStringParser->mUnk0x8) {
			std::string aLevelName = aStringParser->ReadString(true, true);
			LevelInfo* aLevelInfo = GetLevelInfoByName(aLevelName);
			if (aLevelInfo == NULL) {
				theConfigParser->Error("Level not found: " + aLevelName, false, true);
			}
			else {
				aLevelInfo->mUnk0x84 = local_31;
			}

			if (!aStringParser->CheckNextChar(',')) {
				break;
			}
		}
	}

	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "Tip") == 0) {
		std::string aTip;
		if (aStringParser->ReadString(aTip, true, true)) {
			mUnk0x2c.push_back(aTip);
		}
	}
	else {
		theConfigParser->ErrorUnexpectedKey();
	}
}

// FUNCTION: POPCAPGAME1 0x00467d50
void StageMgr::ReadStageConfig(ConfigParser* theConfigParser, StageInfo* theStageInfo)
{
	StringParser* aStringParser = theConfigParser->GetValParser();

	if (stricmp(theConfigParser->mUnk0x64.c_str(), "Level") == 0) {
		SmartPtr<LevelInfo> aLevelInfo = new LevelInfo();
		theStageInfo->mUnk0x5c.push_back(aLevelInfo);

		LevelInfo* iVar4 = theStageInfo->mUnk0x5c.back().get();
		iVar4->mUnk0x14 = aStringParser->ReadString(false, false);
		iVar4->mUnk0xc = theStageInfo->mUnk0x5c.size() - 1;
		iVar4->mUnk0x10 = mUnk0xc.size() - 1;

		if (aStringParser->CheckNextChar(',')) {
			iVar4->mUnk0x34 = aStringParser->ReadString(false, false);
		}
		else {
			iVar4->mUnk0x34 = iVar4->mUnk0x14;
		}

		if (GetThunderballApp() != NULL) {
			if (!GetThunderballApp()->FileExists("levels\\" + iVar4->mUnk0x14 + ".dat")) {
				theConfigParser->Error("Level file not found: " + iVar4->mUnk0x14, false, true);
			}
		}

		mUnk0x1c.insert(std::pair<std::string, SmartPtr<LevelInfo>>(iVar4->mUnk0x14, aLevelInfo));
	}
	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "Dialog") == 0) {
		int aLevelNum = aStringParser->ReadInt() - 1;
		aStringParser->CheckNextChar(',');
		if (aLevelNum < 0) {
			theConfigParser->Error("Invalid level num.", false, true);
		}
		else {
			if (aLevelNum >= theStageInfo->mUnk0x5c.size()) {
				theConfigParser->Error("Invalid level num.", false, true);
			}
			else {
				LevelInfo* aLevelInfo = theStageInfo->GetLevelInfo(aLevelNum);
				aStringParser->ReadHTMLString(aLevelInfo->mUnk0x50);
				if (aStringParser->CheckNextChar(',')) {
					aStringParser->ReadString(aLevelInfo->mUnk0x6c, true, true);
				}
			}
		}
	}
	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "StageDialog") == 0) {
		int aTextNum = aStringParser->ReadInt();
		aStringParser->CheckNextChar(',');
		if (aTextNum - 1 < 0) {
			theConfigParser->Error("Invalid text num.", false, true);
		}

		std::vector<StoryData>& aStoryVector = theStageInfo->mUnk0x8[aTextNum - 1];
		if (aStoryVector.empty()) {
			aStoryVector.push_back(StoryData());
		}

		StoryData& aStoryData = aStoryVector.back();
		aStringParser->ReadHTMLString(aStoryData.mUnk0x0);

		if (aStringParser->CheckNextChar(',')) {
			aStoryData.mUnk0x1c = aStringParser->ReadInt(-1);
		}
	}
	else if (stricmp(theConfigParser->mUnk0x64.c_str(), "Credit") == 0) {
		int aTextNum = aStringParser->ReadInt();
		aStringParser->CheckNextChar(',');
		if (aTextNum - 1 < 0) {
			theConfigParser->Error("Invalid text num.", false, true);
		}

		std::vector<StoryData>& aStoryVector = theStageInfo->mUnk0x8[aTextNum - 1];
		aStoryVector.push_back(StoryData());
		StoryData& aStoryData = aStoryVector.back();
		aStringParser->ReadHTMLString(aStoryData.mUnk0x0);

		if (aStringParser->CheckNextChar(',')) {
			aStoryData.mUnk0x1c = aStringParser->ReadInt(-1);
		}
	}
	else {
		theConfigParser->ErrorUnexpectedKey();
	}
}

// FUNCTION: POPCAPGAME1 0x0043d890
void StageMgr::ResetLastUseTimes()
{
	mUnk0x8 = 0;
	for (int aStage = 0; aStage < (int) mUnk0xc.size(); aStage++) {
		StageInfo* aStageInfo = mUnk0xc[aStage].get();
		for (int aLevel = 0; aLevel < (int) aStageInfo->mUnk0x5c.size(); aLevel++) {
			aStageInfo->mUnk0x5c[aLevel]->mUnk0x8 = -1000;
		}
	}
}
