#include "ReplayFileDialog.h"

#include "Board.h"
#include "DataSync.h"
#include "ImageMgr.h"
#include "LogicMgr.h"
#include "MainMenu.h"
#include "PlayerInfo.h"
#include "ReplayDialog.h"
#include "Res.h"
#include "ThunderButton.h"
#include "ThunderCheckbox.h"
#include "ThunderCommon.h"
#include "ThunderFrame.h"
#include "ThunderballApp.h"

#include <SexyAppFramework/ListWidget.h>
#include <SexyAppFramework/ScrollbarWidget.h>
#include <SexyAppFramework/WidgetManager.h>

using namespace Sexy;

// GLOBAL: POPCAPGAME1 0x650a78
bool ReplayFileDialog::FileInfo::mSortByTime = false;

MyReplayEdit::~MyReplayEdit()
{
}

// FUNCTION: POPCAPGAME1 0x00495e50
void MyReplayEdit::MouseDown(int x, int y, int theClickCount)
{
	if (mUnk0x128) {
		mUnk0x129 = true;
	}
	else {
		EditWidget::MouseDown(x, y, theClickCount);
	}
}

// FUNCTION: POPCAPGAME1 0x00495e90
void MyReplayEdit::MouseUp(int x, int y, int theClickCount)
{
	if (mUnk0x129) {
		mUnk0x129 = false;
	}
	else {
		MouseUp(x, y, theClickCount);
	}
}

// FUNCTION: POPCAPGAME1 0x00495e70
void MyReplayEdit::MouseDrag(int x, int y)
{
	if (!mUnk0x129) {
		EditWidget::MouseDrag(x, y);
	}
}

// FUNCTION: POPCAPGAME1 0x00495e30
void MyReplayEdit::MouseWheel(int theDelta)
{
	mReplayFileDialog->mUnk0x1ac->MouseWheel(theDelta);
}

// FUNCTION: POPCAPGAME1 0x00495ed0
void MyReplayEdit::Update()
{
	EditWidget::Update();
	mUnk0x128 = false;
}

// FUNCTION: POPCAPGAME1 0x0049aec0
void MyReplayEdit::GotFocus()
{
	EditWidget::GotFocus();
	mCursorPos = mUndoCursor;
	mHilitePos = 0;
	mUnk0x128 = true;
}

// FUNCTION: POPCAPGAME1 0x00495eb0
void MyReplayEdit::LostFocus()
{
	EditWidget::LostFocus();
	mUnk0x129 = false;
}

// FUNCTION: POPCAPGAME1 0x004b08b0
void MyReplayEdit::KeyChar(SexyChar theChar)
{
	EditWidget::KeyChar(theChar);
	mReplayFileDialog->SyncSelect(false);
}

// FUNCTION: POPCAPGAME1 0x004b0880
void MyReplayEdit::KeyDown(KeyCode theKey)
{
	EditWidget::KeyDown(theKey);
	mReplayFileDialog->SyncSelect(false);
}

static int gOpenFolderThread = NULL;

// STUB: POPCAPGAME1 0x004b8050
ReplayFileDialog::ReplayFileDialog(Board* theBoard, bool param_2, int param_3, bool param_4) : ThunderDialog(28, true, param_2 ? "Save Replay" : "Show Replay", "", "", BUTTONS_OK_CANCEL)
{
	mBoard = theBoard;
	mUnk0x163 = true;
	mApp = theBoard->mApp;
	mUnk0x1a0 = param_2;
	mUnk0x1a4 = param_3;
	mUnk0x1a1 = param_4;
	mUnk0x1a2 = false;

	if (param_3 == -2) {
		mDialogHeader = "Save All";
	}

	mUnk0x1ac = MakeListWidget(0, this);
	mUnk0x1ac->mItemHeight = 0;
	mUnk0x1ac->mWantsFocus = true;

	mUnk0x1b4 = new ThunderFrame();

	if (mUnk0x1ac == NULL) {
		mUnk0x1b0 = new ScrollbarWidget(0, NULL);
	}
	else {
		mUnk0x1b0 = new ScrollbarWidget(0, mUnk0x1ac);
	}

	mUnk0x1b8 = MakeButton(2, this, "Open Folder", NULL);
	mUnk0x1b8->mNormalRect = mUnk0x1b8->mOverRect;

	if (gOpenFolderThread != NULL) {
		mUnk0x1b8->SetDisabled(true);
		mUnk0x1b8->mLabel = "Opening...";
	}

	mUnk0x1bc = MakeButton(0, this, "Rename", NULL);
	mUnk0x1c0 = MakeButton(1, this, "Delete", NULL);
	mUnk0x1c4 = MakeCheckbox2(3, this, "Sort by Date", 0);

	mUnk0x1ac->mScrollbar = mUnk0x1b0;

	mUnk0x1a8 = new MyReplayEdit(0, this);
	SetupEditWidget(mUnk0x1a8);
	mUnk0x1a8->mMaxChars = 32;
	mUnk0x1a8 = NULL;
	GetFileInfo();

	PlayerInfo* aPlayerInfo = mBoard->mApp->mCurProfile;
	if (aPlayerInfo != NULL) {
		mUnk0x1c4->mChecked = aPlayerInfo->mUnk0xef;
	}

	mUnk0x1c4->mVisible = mUnk0x190.size() <= ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp729,175", 15);
	PopulateFileList();
	if (mUnk0x1a0 == NULL) {
		mYesButton->mLabel = "Play";
		if (aPlayerInfo != NULL) {
			/* TODO */
		}
	}
	else {
		mYesButton->mLabel = "Save";
		mUnk0x1a8->mString = StrFormat("Replay%d");
	}

	if (!mBoard->mVisible || !mBoard->mUnk0xc5 || mUnk0x1a0) {
		mNoButton->mLabel = "Cancel";
	}
	else {
		mNoButton->mLabel = "Main Menu";
	}

	mApp->ClearUpdateBacklog(false);
}

// SYNTHETIC: POPCAPGAME1 0x004b5f20
// Sexy::ReplayFileDialog::`scalar deleting destructor'

// FUNCTION: POPCAPGAME1 0x004b58f0
ReplayFileDialog::~ReplayFileDialog()
{
	if (mUnk0x1ac != NULL) {
		delete mUnk0x1ac;
	}

	if (mUnk0x1a8 != NULL) {
		delete mUnk0x1a8;
	}

	if (mUnk0x1b0 != NULL) {
		delete mUnk0x1b0;
	}

	if (mUnk0x1bc != NULL) {
		delete mUnk0x1bc;
	}

	if (mUnk0x1b8 != NULL) {
		delete mUnk0x1b8;
	}

	if (mUnk0x1c0 != NULL) {
		delete mUnk0x1c0;
	}

	if (mUnk0x1c4 != NULL) {
		delete mUnk0x1c4;
	}

	if (mUnk0x1b4 != NULL) {
		delete mUnk0x1b4;
	}
}

// FUNCTION: POPCAPGAME1 0x004960b0
bool ReplayFileDialog::LoadFile(const std::string& theFileName)
{
	return mBoard->LoadReplayFile(theFileName);
}

// FUNCTION: POPCAPGAME1 0x004960e0
void ReplayFileDialog::KillDialog()
{
	mApp->DoScrollOff(mId);
	mBoard->mWidgetManager->SetFocus(mBoard);
	mBoard->Pause(false);
}

// FUNCTION: POPCAPGAME1 0x0049b2b0
void ReplayFileDialog::RepositionDialog(ThunderDialog* theDialog)
{
	int theY = mUnk0x1bc->mY - theDialog->mHeight - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp747,846", 0);
	if (theY < 10) {
		theY = 10;
	}

	if (theY < mY) {
		theY = mY;
	}

	theDialog->Move(theDialog->mX, theY);
	theDialog->DoScroll(1);
}

// FUNCTION: POPCAPGAME1 0x004b6b50
void ReplayFileDialog::Repopulate()
{
	GetFileInfo();
	PopulateFileList();
	SyncSelect(false);
}

// FUNCTION: POPCAPGAME1 0x004a9b90
void ReplayFileDialog::SyncSelect(bool param_1)
{
	bool bVar4 = mUnk0x1c4->mVisible && mUnk0x1c4->mChecked;
	std::string aSelected = mUnk0x1a8->mString;

	if (aSelected.empty() || _stricmp(mUnk0x1cc.c_str(), aSelected.c_str()) == 0) {
		if (!param_1) {
			return;
		}
	}

	mUnk0x1cc = aSelected;

	bool aFound = false;
	int i;
	for (i = 0; i < (int) mUnk0x1ac->mLines.size(); i++) {
		int aStrcmp = _stricmp(aSelected.c_str(), mUnk0x1ac->mLines[i].c_str());
		if (aStrcmp == 0) {
			aFound = true;
			break;
		}

		if (!bVar4 && aStrcmp < 0) {
			break;
		}
	}

	if (i < 0) {
		mUnk0x1ac->SetSelect(-1);
	}
	else {
		mUnk0x1ac->SetSelect(aFound ? i : -1);

		if (i < mUnk0x1b0->mValue || mUnk0x1b0->mPageSize + mUnk0x1b0->mValue <= i) {
			mUnk0x1b0->SetValue(i);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004a9dd0
void ReplayFileDialog::SyncSelName()
{
	if (-1 < mUnk0x1ac->mSelectIdx) {
		int iVar4 = mUnk0x1ac->GetLineCount();
		if (mUnk0x1ac->mSelectIdx < iVar4) {
			mUnk0x1a8->SetText(mUnk0x1ac->GetStringAt(mUnk0x1ac->mSelectIdx));
		}
	}
	else {
		mUnk0x1a8->SetText("");
	}
}

// FUNCTION: POPCAPGAME1 0x004a9ec0
std::string GetReplayFilePath(ThunderballApp* theApp, const std::string& theFileName)
{
	if (theFileName.empty()) {
		return "";
	}
	else {
		std::string aPath = GetAppDataFolder() + "userdata/replays/" + theFileName + ".pego";
		if (theApp->FileExists(aPath)) {
			return aPath;
		}
		else {
			return GetAppDataFolder() + "userdata/replays/" + theFileName + ".peg";
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004aa110
std::string ReplayFileDialog::GetSelFile()
{
	return GetReplayFilePath(mApp, mUnk0x1a8->mString);
}

// FUNCTION: POPCAPGAME1 0x004aa2a0
void ReplayFileDialog::SaveFile(const std::string& theFileName)
{
	if (mApp->mPlayingDemoBuffer) {
		return;
	}

	MkDir(GetAppDataFolder() + "userdata/replays/");

	DataWriter aWriter;
	if (!aWriter.OpenFile(theFileName)) {
		return;
	}

	aWriter.WriteLong(0x42);
	mApp->EraseFile(theFileName);
	if (mUnk0x1a4 == -2 && 1 < mBoard->mUnk0x174.size()) {
		aWriter.WriteShort(mBoard->mUnk0x174.size());
		for (int i = 0; i < (int)mBoard->mUnk0x174.size(); i++) {
			DataWriter* aWriter2 = mBoard->mUnk0x174[i];
			aWriter.WriteLong(aWriter2->mMemoryLength);
			aWriter.WriteBytes(aWriter2->mMemoryHandle, aWriter2->mMemoryLength);
		}
	} else {
		aWriter.WriteShort(1);
		int dVar7 = mUnk0x1a4;
		if (dVar7 < 0 || dVar7 >= (int)mBoard->mUnk0x174.size()) {
			dVar7 = mBoard->mUnk0x174.size() - 1;
		}

		if (dVar7 >= 0 && dVar7 < (int)mBoard->mUnk0x174.size()) {
			DataWriter* aWriter2 = mBoard->mUnk0x174[dVar7];
			if (aWriter2 != NULL) {
				if (!mBoard->mLogicMgr->mUnk0xf5 && mBoard->mLogicMgr->mUnk0x4 == 2) {
					mBoard->mLogicMgr->WriteClickTimes();
				}
				aWriter.WriteLong(aWriter2->mMemoryLength);
				aWriter.WriteBytes(aWriter2->mMemoryHandle, aWriter2->mMemoryLength);
			}
		}
	}
}

// STUB: POPCAPGAME1 0x004aa4c0
bool ReplayFileDialog::HandleYes(bool param_1)
{
	std::string aFile = GetSelFile();
	if (!mUnk0x1a0) {
		if (!mApp->FileExists(aFile) || !LoadFile(aFile)) {
			ThunderDialog* aDialog = mApp->DoDialogScroll(31, true, "File Error", "Unable to open replay file.", "Ok", BUTTONS_FOOTER);
			RepositionDialog(aDialog);
			return false;
		}

		ImageMgr* aImageMgr = GetImageMgr();
		if (aImageMgr != NULL) {
			aImageMgr->Clear();
		}

		mBoard->mUnk0xc6 = false;
		GetThunderballApp()->mWidgetManager->RemoveWidget(mBoard->mReplayDialog);
		mBoard->mReplayDialog->SetMode(mBoard->mUnk0xc5, 1 < mBoard->mUnk0x174.size(), true);
		if (!mBoard->mVisible) {
			ThunderballApp* anApp = mBoard->mApp;
			anApp->CheckScrollOff(anApp->mMainMenu, 1, true);
			anApp->CleanupScreens(false);
			anApp->ScrollOn(mBoard);
			mBoard->SetVisible(true);
			mBoard->PlayMusic();
		}
	}
	else {
		if (mBoard->mUnk0x174.empty()) {
			return false;
		}

		if (!param_1 && mApp->FileExists(aFile)) {
			std::string aFileName = mUnk0x1a8->mString;
			ThunderDialog* aDialog = mApp->DoDialogScroll(32, true, "Overwrite Replay?", aFileName + " already exists.  Do you want to overwrite it?", "", BUTTONS_YES_NO);
			RepositionDialog(aDialog);
			return false;
		}

		if (mUnk0x1a2) {
			mUnk0x1a2 = false;
			ThunderDialog* aDialog = mApp->DoDialogScroll(33, true, "Save All?", "Would you like to save all the shots in the replay or just this individual shot?", "", BUTTONS_YES_NO);
			aDialog->mYesButton->mLabel = "Save All";
			aDialog->mNoButton->mLabel = "Save Single";
			RepositionDialog(aDialog);
			return false;
		}

		SaveFile(aFile);
	}

	PlayerInfo* aPlayerInfo = mBoard->mApp->mCurProfile;
	if (aPlayerInfo != NULL) {
		aPlayerInfo->mUnk0xd0 = mUnk0x1a8->mString;
		mBoard->mApp->mCurProfile->mUnk0xec;
	}
	return true;
}

// STUB: POPCAPGAME1 0x004b6640
void ReplayFileDialog::PopulateFileList()
{
	mApp->mUnk0x799 = false;
	mUnk0x1ac->RemoveAll();

	ReplayFileDialog::FileInfo::mSortByTime = mUnk0x1c4->mVisible || mUnk0x1c4->mChecked;

	std::sort(mUnk0x190.begin(), mUnk0x190.end());
	for (std::vector<ReplayFileDialog::FileInfo*>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
		ReplayFileDialog::FileInfo* aFileInfo = *it;
		int anIdx = mUnk0x1ac->AddLine(aFileInfo->mFileName, false);

		if (!aFileInfo->mFileName.empty() && (-1 < anIdx)) {
			int iVar7 = mUnk0x1ac->mSelectIdx == 0 ? 0 : mUnk0x1ac->mSelectIdx - 1;

			if (anIdx < iVar7) {
				mUnk0x1ac->mLineColors[anIdx] = Color(ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp730,250", 0x88ff88));
			}
		}
	}
}

// STUB: POPCAPGAME1 0x004b6800
void ReplayFileDialog::GetFileInfo()
{
    mUnk0x190.clear();

    std::string searchPath = GetAppDataFolder() + "userdata/replays/*.peg*";

    WIN32_FIND_DATAA aFindData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &aFindData);

    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }

    bool aNextFile = true;
    while (aNextFile) {
        std::string rawName(aFindData.cFileName);
        std::string fileName = GetFileName(rawName);

        if (!fileName.empty()) {
            fileName[0] = static_cast<char>(toupper(fileName[0]));
        }

        if (StrPrefixNoCase(fileName.c_str(), "replay", 10000000)) {
            DWORD replayId = atoi(fileName.c_str() + 6);
            if (mUnk0x1c8 < replayId) {
                mUnk0x1c8 = replayId;
            }
        }

        FileInfo aFileInfo;
        aFileInfo.mFileName = fileName;
        aFileInfo.mFileTime = aFindData.ftLastWriteTime;
        aFileInfo.mUnk0x18 = (aFindData.dwFileAttributes >> 4) & 1;

        mUnk0x190.push_back(&aFileInfo);

        aNextFile = FindNextFileA(hFind, &aFindData);
    }

    FindClose(hFind);
}

// STUB: POPCAPGAME1 0x004b6b70
void ReplayFileDialog::FinishDeleteFile()
{
	std::string aSelectedFile = mUnk0x1a8->mString;
	aSelectedFile = GetReplayFilePath(mApp, aSelectedFile);

	if (!aSelectedFile.empty()) {
		if (mApp->FileExists(aSelectedFile)) {
			mApp->EraseFile(aSelectedFile);
		}

		for (int i = 0; i < (int) mUnk0x190.size(); ++i) {
			if (stricmp(mUnk0x190[i]->mFileName.c_str(), mUnk0x1a8->mString.c_str()) == 0) {
				mUnk0x1ac->RemoveLine(i);
				if (mUnk0x1ac->mSelectIdx == i) {
					int aNewIdx = mUnk0x1ac->mSelectIdx - 1;
					if (-1 < aNewIdx) {
						mUnk0x1ac->SetSelect(aNewIdx);
					}
					else {
						mUnk0x1ac->SetSelect(0);
					}
				}
				break;
			}
		}

		SyncSelName();
		GetFileInfo();
	}
}

// STUB: POPCAPGAME1 0x004b6d70
bool ReplayFileDialog::FinishRenameFile()
{
	mWidgetManager->SetFocus(mUnk0x1a8);
	if (mApp->GetDialog(30) != NULL) {
		return true;
	}

	std::string aName = mUnk0x1a8->mString;
	// EditDialog::GetString() ??
	return false;
}

// FUNCTION: POPCAPGAME1 0x004b7170
void ReplayFileDialog::CheckboxChecked(int theId, bool checked)
{
	if (theId == 3) {
		PlayerInfo* aPlayerInfo = mBoard->mApp->mCurProfile;
		if (aPlayerInfo != NULL) {
			aPlayerInfo->mUnk0xef = checked;
			aPlayerInfo->mUnk0xec = true;
		}

		PopulateFileList();
		MarkDirty();
	}
}

// STUB: POPCAPGAME1 0x004b70a0
void ReplayFileDialog::DialogButtonDepress(int theDialogId, int theButtonId)
{
	switch (theDialogId) {
	case 29:
		if (theButtonId == 1000) {
			FinishDeleteFile();
			mApp->DoScrollOff(mId);
			return;
		}
		break;
	case 30:
		if (theButtonId == 1000 && !FinishRenameFile()) {
			return;
		}
		break;
	case 32:
		if (theButtonId == 1000) {
			HandleYes(true);

			KillDialog();
		}
	case 33:
		if (theButtonId == 1000) {
			mLastWMUpdateCount = -2;
		}

		HandleYes(true);

		KillDialog();
		break;
	default:
		break;
	}

	mApp->DoScrollOff(mId);
}

// FUNCTION: POPCAPGAME1 0x004960c0
void ReplayFileDialog::EditWidgetText(int theId, const std::string& theText)
{
	ListClosed(1000);
}

// STUB: POPCAPGAME1 0x0049b240
bool ReplayFileDialog::AllowChar(int theId, char theChar)
{
	return false;
}

// STUB: POPCAPGAME1 0x004aa240
void ReplayFileDialog::ListClicked(int theId, int theIdx, int theClickCount)
{
	mUnk0x1ac->GotFocus();
	SyncSelName();
	GetThunderballApp()->PlaySample(SOUND_BUTTON1);
	if (theClickCount == 2) {
		ButtonDepress(1000);
	}
}

// STUB: POPCAPGAME1 0x004aa9b0
void ReplayFileDialog::ButtonDepress(int theId)
{
}

// STUB: POPCAPGAME1 0x00495f50
void ReplayFileDialog::AddedToManager(WidgetManager* theWidgetManager)
{
}

// STUB: POPCAPGAME1 0x00496010
void ReplayFileDialog::RemovedFromManager(WidgetManager* theWidgetManager)
{
}

// FUNCTION: POPCAPGAME1 0x004b7040
void ReplayFileDialog::Update()
{
	ThunderDialog::Update();
	if (mApp->mUnk0x799) {
		Repopulate();
	}

	if (mUnk0x1b8->mDisabled && gOpenFolderThread == NULL) {
		mUnk0x1b8->mLabel = "Open Folder";
		mUnk0x1b8->SetDisabled(false);
	}
}

// FUNCTION: POPCAPGAME1 0x004aa150
void ReplayFileDialog::Draw(Graphics* g)
{
	ThunderDialog::Draw(g);
	g->SetFont(FONT_PLAIN);
	Color aColor = Color(0xffffff);
	g->SetColor(aColor);
	g->DrawString("Name", mYesButton->mX - mX, mUnk0x1a8->mHeight - mY - 4 + mUnk0x1a8->mY);
	DrawEditBox(g, mUnk0x1a8);
}

// FUNCTION: POPCAPGAME1 0x0049af20
void ReplayFileDialog::Resize(int theX, int theY, int theWidth, int theHeight)
{
	ThunderDialog::Resize(theX, theY, theWidth, theHeight);
	int aLeft = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp731,306", 10) + GetLeft();
	int aTop = GetTop();
	int aWidth = GetWidth() - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp732,308", 15);

	mUnk0x1b8->Layout(LAY_SameLeft | LAY_Above | LAY_SameWidth | LAY_SameHeight, mYesButton, 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp733,310", 0), 0, 0);
	mUnk0x1bc->Layout(LAY_SameLeft | LAY_Above | LAY_SameWidth | LAY_SameHeight, mUnk0x1b8, 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp734,311", 0), 0, 0);
	mNoButton->Layout(LAY_Right | LAY_Above | LAY_SameWidth | LAY_SameHeight, mYesButton, 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp735,312", 0), 0, 0);
	mUnk0x1c0->Layout(LAY_SameLeft | LAY_Above | LAY_SameWidth | LAY_SameHeight, mNoButton, 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp736,313", 0), 0, 0);
	mUnk0x1a8->Layout(LAY_SameLeft | LAY_Above, mUnk0x1bc, 65, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp737,314", -10), 0, 0);
	mUnk0x1a8->Layout(LAY_GrowToRight, mUnk0x1c0, 0, 0, 0, 0);
	mYesButton->Layout(LAY_GrowToRight, mNoButton, 0, 0, 0, 0);
	mUnk0x1c4->Layout(LAY_Above | LAY_SetLeft, mUnk0x1a8, (mWidth - mUnk0x1c4->mWidth) / 2 + mX, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp738,317", -20), 0, 0);

	int aHeight;
	if (mUnk0x1c4->mVisible) {
		aHeight = (mUnk0x1c4->mY - aTop) - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp740,323", 10);
	}
	else {
		aHeight = (mUnk0x1a8->mY - aTop) - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp739,321", 20);
	}

	mUnk0x1ac->Resize(aLeft, aTop, aWidth, aHeight);

	mUnk0x1b0->SetVisible(mUnk0x1b0->GetThumbSize() != 0);

	if (mUnk0x1b0->mVisible) {
		mUnk0x1ac->Resize(aLeft, aTop, aWidth - 16, aHeight);
	}

	mUnk0x1b0->ResizeScrollbar(aWidth - 16 + aLeft, aTop, 16, aHeight);
	mUnk0x1b4->Layout(LAY_SameLeft | LAY_SameTop | LAY_SameHeight, mUnk0x1ac, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp741,333", -8), ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp742,333", -8), 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp743,333", 0x10));

	mUnk0x1b4->Layout(LAY_GrowToRight, mUnk0x1b0, 0, 0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp744,334", 8), 0);
}

// STUB: POPCAPGAME1 0x00495ef0
int ReplayFileDialog::GetPreferredHeight(int theWidth)
{
	int theHeight = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp745,341", 260);
	theHeight += Dialog::GetPreferredHeight(theWidth);

	/*if (mUnk0x1c4) {
		theHeight += ModVal(0,"SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\ReplayFileDialog.cpp746,343", 80);

	}*/

	return theHeight;
}
