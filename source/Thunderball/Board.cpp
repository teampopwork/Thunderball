#include "Board.h"

#include "AIMgr.h"
#include "Ball.h"
#include "Brick.h"
#include "CharacterDialog.h"
#include "CharacterMgr.h"
#include "CollisionMgr.h"
#include "ConstEnums.h"
#include "DataSync.h"
#include "DebugMgr.h"
#include "EffectMgr.h"
#include "EndLevelDialog.h"
#include "FileDialog.h"
#include "FloatingTextMgr.h"
#include "GameStats.h"
#include "Gun.h"
#include "ImageMgr.h"
#include "InterfaceMgr.h"
#include "LevelEditor.h"
#include "Line.h"
#include "LogicMgr.h"
#include "PegInfo.h"
#include "PhysObj.h"
#include "PlayerInfo.h"
#include "Poly.h"
#include "ReplayDialog.h"
#include "Res.h"
#include "SlotMachineDialog.h"
#include "SoundMgr.h"
#include "StageMgr.h"
#include "StatsMgr.h"
#include "ThunderButton.h"
#include "ThunderCommon.h"
#include "ThunderDialog.h"
#include "ThunderballApp.h"
#include "TrophyMgr.h"
#include "TypingCheck.h"

#include <SexyAppFramework/Common.h>
#include <SexyAppFramework/D3DInterface.h>
#include <SexyAppFramework/DDInterface.h>
#include <SexyAppFramework/Graphics.h>
#include <SexyAppFramework/MemoryImage.h>
#include <SexyAppFramework/ModVal.h>
#include <SexyAppFramework/MusicInterface.h>
#include <SexyAppFramework/SexyMatrix.h>
#include <SexyAppFramework/SmartPtr.h>
#include <SexyAppFramework/WidgetManager.h>
#include <list>

using namespace Sexy;

bool Board::mGenImageOnLoad = false;
bool Board::mSlowMoPending = false;

// FUNCTION: POPCAPGAME1 0x004238a0
Board::Board(ThunderballApp* theApp)
{
	mApp = theApp;
	mAIMgr = new AIMgr(this);
	mCharacterMgr = theApp->mCharacterMgr;
	mCollisionMgr = new CollisionMgr();
	mDebugMgr = new DebugMgr(this);
	mEffectMgr = new EffectMgr();
	mFloatingTextMgr = new FloatingTextMgr();
	mInterfaceMgr = new InterfaceMgr(this);
	mLevelEditor = new LevelEditor(this);
	mLogicMgr = new LogicMgr(this);
	mSoundMgr = new SoundMgr();
	mReplayDialog = new ReplayDialog(this);
	mEndLevelDialog = new EndLevelDialog(this);
	mSlotMachineDialog = new SlotMachineDialog(this);

	mUnk0x1a8 = 0x4b;
	mUnk0x1ac = 0x28;
	mUnk0x1b0 = 0x28a;
	mUnk0x170 = 0;
	mUnk0x1b4 = 0x230;
	mUnk0xc1 = false;
	mUnk0xc2 = false;
	mUnk0xc3 = false;
	mUnk0xea = false;
	mUnk0xc7 = false;
	mUnk0xc0 = true;
	mUnk0x11d = true;
	mUnk0x11e = false;
	mUnk0x120 = true;
	mUnk0x121 = false;
	mUnk0x122 = false;
	mUnk0x123 = false;
	mUnk0xcc = 0;
	mUnk0xd0 = 0xfa;
	mUnk0xc8 = 0;
	mUnk0xd4 = 0;
	mUnk0xd8 = 0x14;
	mUnk0x1d0 = 0;
	mUnk0x1b8 = 0;
	mUnk0x1bc = 0;
	mUnk0x1c0 = 0;
	mUnk0xec = 0;
	mUnk0xf0 = 0;
	mUnk0xf4 = 0;
	mUnk0x1c8 = 0;
	mUnk0x1cc = 0;
	mUnk0x130 = 0;
	mUnk0x188 = 0;
	mUnk0x18c = 0;

	mGun = new Gun(this);

	float fVar25 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp3,147", 0x46) - mUnk0x1ac;
	float fVar26 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp2,147", 400) - mUnk0x1a8;
	mGun->SetPos(fVar25, fVar26);

	mMenuButton = MakeEmbeddedButton(0, this, IMAGE_DLG_MENU, false);
	mMenuButton->Move(
		ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp4,153", 0xc),
		ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp5,153", 0x21c)
	);
	mMenuButton->mUnk0x148 = false;
	AddWidget(mMenuButton);

	mReplayButton = MakeEmbeddedButton(1, this, IMAGE_DLG_INSTANTREPLAY, false);
	mReplayButton->Move(
		ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp6,158", 0x2e0),
		ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp7,158", 0x21c)
	);
	mReplayButton->mUnk0x148 = false;
	mReplayButton->mDisabled = true;
	mReplayButton->mUnk0x158 = false;
	AddWidget(mReplayButton);

	char* checkStrs[] = {"kathy", "steve", "shanon", "zoom", "scott", "seattle", "piano", "pitcher", "tennis", NULL};
	for (int i = 0; checkStrs[i] != NULL; i++) {
		mTypingCheckList[i] = new TypingCheck(checkStrs[i]);
	}

	Clear(true);
}

// FUNCTION: POPCAPGAME1 0x004299a0
Board::~Board()
{
	CheckIncTip();
	delete mCollisionMgr;
	delete mDebugMgr;
	delete mEffectMgr;
	delete mFloatingTextMgr;
	delete mInterfaceMgr;
	delete mLevelEditor;
	delete mLogicMgr;
	delete mSoundMgr;
	delete mReplayDialog;

	if (mEndLevelDialog->mWidgetManager != NULL) {
		GetThunderballApp()->mWidgetManager->RemoveWidget(mEndLevelDialog);
	}

	if (mSlotMachineDialog->mWidgetManager != NULL) {
		GetThunderballApp()->mWidgetManager->RemoveWidget(mSlotMachineDialog);
	}

	delete mEndLevelDialog;
	delete mSlotMachineDialog;

	for (int i = 0; i < 9; i++) {
		delete mTypingCheckList[i];
	}

	DeleteReplays(false);
	RemoveAllWidgets(true, false);
}

// FUNCTION: POPCAPGAME1 0x00402fd0
void Board::AddedToManager(WidgetManager* theWidgetManager)
{
	Widget::AddedToManager(theWidgetManager);
}

// FUNCTION: POPCAPGAME1 0x00406bf0
void Board::RemovedFromManager(WidgetManager* theWidgetManager)
{
	Widget::RemovedFromManager(theWidgetManager);
	NotifyRemoving();
}

// FUNCTION: POPCAPGAME1 0x004025a0
void Board::GotFocus()
{
	Widget::GotFocus();
}

// FUNCTION: POPCAPGAME1 0x004025b0
void Board::LostFocus()
{
	Widget::LostFocus();
}

// FUNCTION: POPCAPGAME1 0x00402790
void Board::MouseMove(int theX, int theY)
{
	if (!mDebugMgr->MouseMove(theX, theY)) {
		mLogicMgr->MouseMove(theX, theY);
	}
}

// FUNCTION: POPCAPGAME1 0x004027d0
void Board::MouseDrag(int theX, int theY)
{
	if (!mDebugMgr->MouseDrag(theX, theY)) {
		mLogicMgr->MouseDrag(theX, theY);
	}
}

// FUNCTION: POPCAPGAME1 0x00402810
void Board::MouseDown(int theX, int theY, int theClickCount)
{
	if (mUnk0x1c0 != mUpdateCnt) {
		if (mUnk0x130 != 0) {
			mUnk0x130 = 1;
		}
	}
	else if (!mDebugMgr->MouseDown(theX, theY, theClickCount)) {
		if (mUnk0x1b8 != 0) {
			Pause(false);
		}
		else {
			mLogicMgr->MouseDown(theX, theY, theClickCount, false, false);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004028a0
void Board::MouseUp(int theX, int theY, int theClickCount)
{
	if (!mDebugMgr->MouseUp(theX, theY, theClickCount) && (mUnk0x1b8 == 0)) {
		mLogicMgr->MouseUp(theX, theY, theClickCount, false);
	}
}

// FUNCTION: POPCAPGAME1 0x004028f0
void Board::MouseEnter()
{
	if (!mDebugMgr->MouseEnter()) {
		mLogicMgr->MouseEnter();
	}
}

// FUNCTION: POPCAPGAME1 0x00402910
void Board::MouseLeave()
{
	if (!mDebugMgr->MouseLeave()) {
		mLogicMgr->MouseLeave();
	}
}

// FUNCTION: POPCAPGAME1 0x00402930
void Board::KeyDown(KeyCode theKey)
{
	if (!mUnk0xea && !mLogicMgr->KeyDown(theKey) && (mUnk0x1b8 == 0)) {
		if (theKey == KEYCODE_RETURN) {
			MouseDown(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 1);
		}
		else if (theKey == KEYCODE_LEFT) {
			mLogicMgr->MouseWheel(-1);
		}
		else if (theKey == KEYCODE_RIGHT) {
			mLogicMgr->MouseWheel(1);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00406ec0
void Board::MouseWheel(int theDelta)
{
	if (!mDebugMgr->MouseWheel(theDelta) && (mUnk0x1b4 == 0)) {
		mLogicMgr->MouseWheel(theDelta);
	}
}

// FUNCTION: POPCAPGAME1 0x00406f70
void Board::DrawOverlay(Graphics* g)
{
	g->Translate(mUnk0x114, mUnk0x118);

	Graphics aBoardG(*g);
	aBoardG.Translate(mUnk0x1a8, mUnk0x1ac);

	bool isZoomed = DoZoom(g);

	mEffectMgr->Draw(&aBoardG, 2);
	mFloatingTextMgr->Draw(&aBoardG, 2);

	if (mCharacterMgr->mUnk0x90 != 0) {
		mCharacterMgr->Draw(g, this);
	}

	if (isZoomed) {
		mApp->mDDInterface->mD3DInterface->PopTransform();
	}

	mEffectMgr->Draw(&aBoardG, 3);
	mFloatingTextMgr->Draw(&aBoardG, 3);

	if (mUnk0x108 > 0 && g->mIs3D) {
		SexyTransform2D aTransform;
		float aScale = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp83,3296", 0.1f);

		aScale = (aScale * (20 - mUnk0x108)) / 20.0f + 1.0f;

		if (aScale > 1.0f) {
			aTransform.Translate(-mWidth / 2.0f, -mHeight / 2.0f);
			aTransform.Scale(aScale, aScale);
			aTransform.Translate(mWidth / 2.0f, mHeight / 2.0f);

			mApp->mDDInterface->mD3DInterface->PushTransform(aTransform, true);
		}

		int aColor = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp84,3307", 0xFFFFFF);
		g->SetColorizeImages(true);
		g->SetColor(Color(aColor));

		DrawScreenFrame(g);
		g->DrawImage(IMAGE_FEVERCAM, 0, 0);

		g->SetColorizeImages(false);

		if (aScale > 1.0f) {
			mApp->mDDInterface->mD3DInterface->PopTransform();
		}
	}

	int aDialogAlpha = mUnk0x1bc;
	if (aDialogAlpha != 0) {

		if (mSlotMachineDialog->mWidgetManager != NULL) {
			mUnk0x1bc = 0;

			Graphics aSlotG(*g);
			aSlotG.ClipRect(mSlotMachineDialog->GetRect());
			aSlotG.Translate(mSlotMachineDialog->mX, mSlotMachineDialog->mY);

			mSlotMachineDialog->Draw(&aSlotG);

			mUnk0x1bc = aDialogAlpha;
		}

		if (mApp->mUpsellScreen == NULL &&
			mApp->mDialogMap.empty() &&
			(!mEndLevelDialog->mVisible || mEndLevelDialog->mWidgetManager == NULL)) {
			int aMod100 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp85,3335", 100);

			// Draw dimming rect
			g->SetColor(Color(0, (aMod100 * mUnk0x1bc) / 10));
			g->FillRect(0, 0, mWidth, mHeight);

			g->SetColor(Color(0xffffff, (mUnk0x1bc * 255) / 10));

			g->SetColorizeImages(true);
			g->DrawImage(IMAGE_PAUSED, (mWidth - IMAGE_PAUSED->mWidth) / 2, (mHeight - IMAGE_PAUSED->mHeight) / 2);
			g->SetColorizeImages(false);
		}
	}

	g->Translate(-mUnk0x114, -mUnk0x118);
}

// FUNCTION: POPCAPGAME1 0x00410e10
void Board::Update()
{
	Widget::Update();

	if (EditingLevel()) {
		return;
	}

	if (mUnk0x1bc != 0 || mUnk0x1b8 != 0) {
		if (mApp->mDialogMap.size() == 0) {
			if (mUnk0x1b8 == 0) {
				if (mUnk0x1bc > 0) {
					mUnk0x1bc--;
					MarkDirty();
				}
			}
			else if (mUnk0x1bc < 10) {
				mUnk0x1bc++;
				MarkDirty();
			}
		}
		else if (mUnk0x1bc != 0) {
			mUnk0x1bc = 0;
			MarkDirty();
		}
	}

	if (mUnk0x1c8 != 0 && mUnk0xb4 == 6) {
		mUnk0x1c8--;
		MarkDirty();
		return;
	}

	if (mUnk0x1cc != 0) {
		mUnk0x1cc--;
	}

	if (!mIsOver || mUnk0x1b8 != 0) {
		mUnk0x12c = false;
	}
	else {
		int aMouseX = mWidgetManager->mLastMouseX;
		int aMouseY = mWidgetManager->mLastMouseY;

		if ((!mReplayButton->mDisabled &&
			 mReplayButton->mX <= aMouseX &&
			 mReplayButton->mY - 10 <= aMouseY) ||
			(aMouseX <= mMenuButton->mWidth + mMenuButton->mX &&
			 mMenuButton->mY - 10 <= aMouseY)) {
			mUnk0x12c = false;
		}
		else {
			mUnk0x12c = (mSlotMachineDialog->mWidgetManager == NULL);
		}
	}

	int anUpdateCount = 1;
	if (mLogicMgr->mUnk0xf5 == 0 || !mReplayDialog->IsFast()) {
		if (mWidgetManager->IsRightButtonDown() && !mReplayButton->mIsOver) {
			if (mLogicMgr->mUnk0x4 == 2) {
				if (mUnk0x11e) {
					SetSlowMo(false, 250);
					anUpdateCount = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp106,3868", 4);
				}
			}
			else {
				SetSlowMo(false, 250);
				anUpdateCount = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp105,3863", 8);
			}
		}
	}
	else {
		SetSlowMo(false, 250);
		mUnk0xe4 = 0;
		anUpdateCount = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp104,3844", 4);
	}

	if (mUnk0x1d0 > 0) {
		anUpdateCount += mUnk0x1d0;
		mUnk0x1d0 = 0;
	}

	if (anUpdateCount > 0) {
		for (int i = 0; i < anUpdateCount; i++) {

			if (mUnk0x1b8 != 0 || mSlotMachineDialog->mWidgetManager != NULL) {
				mCharacterMgr->UpdatePaused();
				mInterfaceMgr->UpdatePaused();
				break;
			}

			if (mWidgetManager->mKeyDown[KEYCODE_UP]) {
				mLogicMgr->MouseWheel(ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp107,3911", -5));
			}
			if (mWidgetManager->mKeyDown[KEYCODE_DOWN]) {
				mLogicMgr->MouseWheel(ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp108,3913", 5));
			}

			if (mUnk0xe4 > 0) {
				if (mLogicMgr->mUnk0xf5 == 0) {
					mUnk0xe4 = 0;
				}
				else {
					mCharacterMgr->UpdatePaused();
					mUnk0xe4--;
					continue;
				}
			}

			UpdateSlowMo();

			if (!mUnk0xc2) {
				mUnk0x1c4++;
			}
			if (mUnk0x10c != 0) {
				mUnk0x10c--;
			}

			UpdateMgrs();

			if (mLogicMgr->mUnk0x4 != 10) {
				UpdateObjects(false);
			}

			UpdateZoom();
			MarkDirty();
		}
	}

	if (mUnk0x121) {
		mUnk0x121 = false;
		mMenuButton->mMouseVisible = true;
		mReplayButton->mMouseVisible = true;
		mReplayDialog->SetMouseVisibility(true);
	}

	bool shouldShowReplayBtn = false;
	if ((mLogicMgr->mUnk0x4 == 1 || mLogicMgr->mUnk0x4 == 5) && mUnk0x174.size() != 0) {
		shouldShowReplayBtn = true;
	}

	if (mReplayButton->mMouseVisible != shouldShowReplayBtn && mUnk0x1b8 == 0) {
		mReplayButton->SetDisabled(!shouldShowReplayBtn);
		mReplayButton->mMouseVisible = shouldShowReplayBtn;
		MarkDirty();
	}
}

// FUNCTION: POPCAPGAME1 0x00425f00
void Board::ButtonDepress(int theId)
{
	if (mUnk0x108 == 0) {
		if ((theId == 1) && (mLogicMgr->mUnk0x4 == 1 || mLogicMgr->mUnk0x4 == 5) && (mUnk0xfc != 0) && (mReplayDialog->mWidgetManager == NULL)) {
			mReplayDialog->SetMode(false, mReplayButton->mUnk0x150, true);
			ShowReplay(-1, false);
			ShowReplayDialog();
		}
		else if (theId == 0) {
			mApp->DoOptionsDialog();
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0042df70
void Board::KeyChar(SexyChar theChar)
{
	bool bVar1 = mUnk0xea;
	if (mDebugMgr->KeyChar(theChar)) {
		mUnk0xea = false;
		if (bVar1) {
			mApp->KillDialog(1);
			mApp->KillDialog(0x23);
			mApp->KillDialog(0xd);
		}
	}
	else {
		if (!mUnk0xea) {
			if (mLogicMgr->KeyChar(theChar) && (mUnk0x1b8 == 0 || theChar == ' ')) {
				for (int i = 0; i < 9; i++) {
					if (mTypingCheckList[i]->Check(theChar)) {
						ActivateTypingCheck(i);
					}
				}
				if (theChar == ' ') {
					Pause(false);
				}
			}
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00425290
void Board::Draw(Graphics* g)
{
	if (EditingLevel()) {
		return;
	}

	if (mUnk0x1c8 != 0 && mUnk0xb4 == 6) {
		DrawScreenSaver(g);
		return;
	}

	if (mUnk0x10c == 0) {
		mUnk0x110 = 0;
		mUnk0x114 = 0;
		mUnk0x118 = 0;
	}
	else {
		if (mUnk0x110 == 0) {
			mUnk0x114 = rand() % 5 - 2;
			mUnk0x118 = rand() % 5 - 2;
		}
		else {
			mUnk0x114 = rand() % 3 - 1;
			mUnk0x118 = rand() % 3 - 1;
		}

		g->Translate(mUnk0x114, mUnk0x118);
	}

	Rect aRect = Rect(mUnk0x1a8, mUnk0x1ac, mUnk0x1b0, mUnk0x1b4);
	Graphics aGraphics1(*g);
	Graphics aGraphics2(*g);
	aGraphics1.ClipRect(aRect);
	aGraphics1.Translate(mUnk0x1a8, mUnk0x1ac);
	aGraphics2.Translate(mUnk0x1a8, mUnk0x1ac);
	CreateLayers();

	int local_2c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp67,3052", 10);
	int local_28 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp68,3053", 0);
	bool doZoom = DoZoom(g);
	if (doZoom) {
		aGraphics1.mClipRect = Rect(-10000, -10000, 20000, 20000);
	}

	if (mLogicMgr->mUnk0x4 == 8) {
		if (local_2c >= mLogicMgr->mUnk0x8) {
			g->SetColor(Color(local_28));
			g->FillRect(aRect);
		}
		else if (mLogicMgr->mUnk0x8 > local_2c || (mLogicMgr->mUnk0x8 - local_2c) > 19) {
			int anAlpha = mLogicMgr->mUnk0x8 - local_2c;
			g->SetColor(Color(local_28));
			g->FillRect(aRect);
			aGraphics1.SetColorizeImages(true);
			aGraphics1.SetColor(Color(0xffffff, anAlpha * 0xff / 20));
		}
		else if (mUnk0xe8 == 0 || PhysObj::mOutlineMode == 2) {
			g->SetColor(Color(local_28));
			g->FillRect(aRect);
		}
	}

	for (std::vector<PhysObj*>::iterator it = mUnk0x1f4.begin(); it != mUnk0x1f4.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	aGraphics1.SetColorizeImages(false);
	mLogicMgr->DrawBack(g);
	mEffectMgr->Draw(&aGraphics1, -1);

	for (std::vector<PhysObj*>::iterator it = mUnk0x204.begin(); it != mUnk0x204.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	for (std::vector<PhysObj*>::iterator it = mUnk0x214.begin(); it != mUnk0x214.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	mEffectMgr->Draw(&aGraphics2, 0);
	mFloatingTextMgr->Draw(&aGraphics2, -1);

	for (std::list<SmartPtr<Ball>>::iterator it = mUnk0x19c.begin(); it != mUnk0x19c.end(); ++it) {
		Ball* aBall = *it;
		if (aBall->mUnk0x25) {
			aBall->Draw(&aGraphics1);
		}
	}

	int gunVar = mGun->mUnk0x1a4;
	bool bVar4;
	if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp69,3131", 0x14) <= gunVar || gunVar <= ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp70,3131", 0x276) || (mUnk0x12c != 0 || mLogicMgr->mUnk0x244[mLogicMgr->mUnk0x128])) {
		bVar4 = false;
	}
	else {
		if ((mLogicMgr->mUnk0x4 == 1 || mLogicMgr->mUnk0x4 == 10)) {
			bVar4 = true;
		}
		else {
			bVar4 = false;
		}
		mGun->DrawGuide(&aGraphics1, bVar4);
		bVar4 = true;
	}

	for (std::vector<PhysObj*>::iterator it = mUnk0x224.begin(); it != mUnk0x224.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	for (std::vector<PhysObj*>::iterator it = mUnk0x244.begin(); it != mUnk0x244.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	mEffectMgr->Draw(&aGraphics2, 1);
	if (mApp->mUpsellScreen == NULL) {
		if (g->mIs3D || ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp71,3155", true)) {
			DrawShadow(
				g,
				ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp72,3156", 0x4c),
				ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp73,3156", 0x31),
				false
			);
		}

		mCharacterMgr->DrawBack(&aGraphics2, g, this);
		if (mUnk0x1cc == 0 || mCharacterMgr->mUnk0x90 == 0) {
			mCharacterMgr->Draw(g, this);
		}
		else {
			DeferOverlay(2);
		}
		mInterfaceMgr->DrawBack(g);
		mInterfaceMgr->DrawFront(g);
		mCharacterMgr->DrawFront(&aGraphics2, g, this);
		mInterfaceMgr->DrawSuperFront(g);
	}

	if (!bVar4 && mUnk0x12c || mLogicMgr->mUnk0x244[mLogicMgr->mUnk0x128]) {
		if (mLogicMgr->mUnk0x4 == 1 || mLogicMgr->mUnk0x4 == 10) {
			bVar4 = true;
		}
		else {
			bVar4 = false;
		}
		mGun->DrawGuide(&aGraphics1, bVar4);
	}

	for (std::vector<PhysObj*>::iterator it = mUnk0x234.begin(); it != mUnk0x234.end(); ++it) {
		(*it)->Draw(&aGraphics1);
	}

	mFloatingTextMgr->Draw(&aGraphics2, 0);
	mFloatingTextMgr->Draw(&aGraphics2, 1);
	mAIMgr->Draw(&aGraphics2);
	mLogicMgr->Draw(g);

	for (std::list<SmartPtr<Ball>>::iterator it = mUnk0x19c.begin(); it != mUnk0x19c.end(); ++it) {
		Ball* aBall = *it;
		int iVar9 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp74,3188", 100);
		int iVar11 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp75,3189", 100);
		float local_28 = (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp76,3191", 400) - mUnk0x1a8) - iVar9;
		float local_2c = (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp77,3192", 67) - mUnk0x1ac) - iVar11;
		float local_44 = (iVar9 * 2) + local_28;
		float local_14 = (iVar11 * 2) + local_2c;
		if (!ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp78,3195", false)) {
			aGraphics2.SetColor(Color(0xffffff));
			aGraphics2.DrawRect(local_14 - local_2c, local_44 - local_28, local_28, local_2c);
		}

		if (aBall->mLeft <= local_44 && (local_28 < aBall->mRight != aBall->mTop <= local_14) && aBall->mTop <= local_14 && (local_2c < aBall->mRight != aBall->mBottom == local_2c)) {
			aBall->Draw(&aGraphics1);
		}

		if (mLogicMgr->mUnk0x55) {
			aGraphics2.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
			if (!g->mIs3D) {
				aGraphics2.DrawImageF(IMAGE_YINYANG, aBall->mUnk0x134 - IMAGE_YINYANG->mWidth * -0.5f, aBall->mUnk0x138 - IMAGE_YINYANG->mHeight * -0.5f);
			}
			else {
				Transform aTransform;
				aTransform.Scale(1.0f, 1.0f);
				double local_20 = mUpdateCnt % ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp80,3216", 100);
				float fVar5 = local_20;
				local_20 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp79,3216", 0.0628) * fVar5;
				aTransform.RotateRad(local_20);
				aGraphics2.DrawImageTransform(IMAGE_YINYANG, aTransform, aBall->mUnk0x134, aBall->mUnk0x138);
			}
		}
	}

	if (mUnk0xc7 != false) {
		g->DrawImage(
			IMAGE_TINYBLUERIBBON,
			ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp81,3259", 0x2e4),
			ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp82,3259", 4)
		);
	}

	if (doZoom) {
		mApp->mDDInterface->mD3DInterface->PopTransform();
	}

	g->Translate(-mUnk0x114, -mUnk0x118);
	DeferOverlay();
}

// FUNCTION: POPCAPGAME1 0x00402280
void Board::ShowEndLevelDialog()
{
	if (mLogicMgr->mUnk0x124) {
		if (mApp->mCurProfile != NULL && mApp->mCurProfile->mUnk0xee) {
			mApp->mCurProfile->mUnk0xee = false;
			mApp->mCurProfile->mUnk0xec = true;
		}
	}

	mEndLevelDialog->SetVisible(true);
	mWidgetManager->AddWidget(mEndLevelDialog);
}

// FUNCTION: POPCAPGAME1 0x00402480
void Board::RemoveSlotMachineDialog()
{
	if (mSlotMachineDialog->mWidgetManager != NULL) {
		mWidgetManager->RemoveWidget(mSlotMachineDialog);
		mSoundMgr->PauseMusic(false);
		mUnk0x1c0 = 0;
		mIsOver = Contains(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY);
	}
}

// FUNCTION: POPCAPGAME1 0x00406a20
void Board::SubmitTotalStats()
{
	if (!mUnk0x11f && !mLogicMgr->mUnk0x124) {
		if ((mApp->mGameMode == ADVENTURE || mApp->mGameMode == QUICK_PLAY || mApp->mGameMode == CHALLENGE) && (0 < mLogicMgr->mUnk0x248[0].mUnk0x0)) {
			mUnk0x11f = true;
			mApp->mCurProfile->AddTotalStats(mLogicMgr->mUnk0x248[0]);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00402000
bool Board::Cheated()
{
	return mDebugMgr->mUnk0x20;
}

// FUNCTION: POPCAPGAME1 0x00402010
bool Board::HasShot()
{
	return mLogicMgr->mUnk0x248[0].mUnk0x0 > 0;
}

// FUNCTION: POPCAPGAME1 0x00402030
void Board::PositionReplayDialog()
{
	int iVar2 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp8,672", 0x48);
	int iVar3 = mReplayDialog->GetPreferredHeight(iVar2);
	int iVar5 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp10,676", 600) - iVar3;
	int iVar4 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp9,675", 0x31e);

	if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp11,678", 10) < mUnk0x108) {
		if (mApp->Is3DAccelerated()) {
			iVar4 -= (mUnk0xfc - 10) * ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp13,682", 0x10) / 10;
			iVar5 += (mUnk0xfc - 10) * ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp12,681", 0x10) / 10;
		}
	}

	mReplayDialog->Resize(iVar4, iVar5, iVar2, iVar3);
}

// FUNCTION: POPCAPGAME1 0x00402130
void Board::ShowReplayDialog()
{
	mLogicMgr->mUnk0xf5 = 1;
	mReplayDialog->StopBlinkingButtons();
	if (mReplayDialog->mWidgetManager == NULL) {
		PositionReplayDialog();
		if (mUnk0xc5 == 0) {
			mReplayDialog->DoScroll(true);
			// STRING: POPCAPGAME1 0x005d2868
			mReplayDialog->mY = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp14,813", 10) + mReplayDialog->mHeight - IMAGE_DLG_REPLAYTOP->mHeight;
		}
		mWidgetManager->AddWidget(mReplayDialog);
	}
}

// FUNCTION: POPCAPGAME1 0x004021b0
void Board::RecordTrophyResult(bool param_1)
{
	if (mUnk0x128 != 0 && mUnk0xb4 == 4) {
		StatsMgr* aStatsMgr = mApp->mStatsMgr;
		TrophyStats* aStats = aStatsMgr->GetStatsForTrophy(mUnk0x128->mId);
		if (param_1) {
			aStats->mUnk0x0 += 1;
		}
		else {
			aStats->mUnk0x4 += 1;
		}
		aStatsMgr->Save(NULL);
	}
}

// FUNCTION: POPCAPGAME1 0x00402210
void Board::ResizeEndLevelDialog()
{
	int iVar1 = mEndLevelDialog->GetPreferredHeight(mEndLevelDialog->mWidth);
	int iVar4 = (600 - iVar1) / 2;

	if (iVar4 < 55) {
		iVar4 = 55;
	}

	if (590 < iVar4 + iVar1) {
		iVar4 = 590 - iVar1;
	}

	mEndLevelDialog->Resize((800 - mEndLevelDialog->mWidth) / 2, iVar4, mEndLevelDialog->mWidth, iVar1);
}

// FUNCTION: POPCAPGAME1 0x004022f0
void Board::DoCharacterDialog(bool param_1)
{
	mUnk0xea = 1;
	CharacterDialog* aDialog = new CharacterDialog(this);
	int iVar1 = aDialog->mWidth;
	int iVar5 = 0;
	if (aDialog->mUnk0x219 != 0) {
		// STRING: POPCAPGAME1 0x005d28e0
		iVar5 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp16,1076", 0x28);
	}
	else {
		// STRING: POPCAPGAME1 0x005d28a4
		iVar5 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp17,1076", 0x3c);
	}

	aDialog->Resize((800 - iVar1) / 2, iVar5, iVar1, aDialog->GetPreferredHeight(iVar5));
	if (param_1) {
		aDialog->DoScroll(true);
	}
	mApp->AddDialog(aDialog->mId, aDialog);
}

// FUNCTION: POPCAPGAME1 0x004023f0
void Board::DoSlotMachineDialog(Ball* param_1, PhysObj* param_2)
{
	mSoundMgr->PauseMusic(true);
	mSlotMachineDialog->Init(param_1, param_2);
	mSlotMachineDialog->Resize((800 - mSlotMachineDialog->mWidth) / 2, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp19,1118", 0x8c), mSlotMachineDialog->mWidth, mSlotMachineDialog->mHeight);
	mSlotMachineDialog->DoScroll(true);
	mWidgetManager->AddWidget(mSlotMachineDialog);
}

// FUNCTION: POPCAPGAME1 0x00402500
void Board::NotifyRemoving()
{
	mSoundMgr->PauseMusic(false);
	mWidgetManager->RemoveWidget(mLevelEditor);
	mWidgetManager->RemoveWidget(mReplayDialog);
	mWidgetManager->RemoveWidget(mSlotMachineDialog);

	if (mEndLevelDialog->mWidgetManager != NULL || mEndLevelDialog->mVisible || mWidgetManager == NULL) {
		mWidgetManager->RemoveWidget(mEndLevelDialog);
	}
	else {
		mEndLevelDialog->DoScrollOff(0);
		mApp->KillDialog(1);
		mApp->KillDialog(0x23);
	}
}

// FUNCTION: POPCAPGAME1 0x004025c0
void Board::Pause(bool param_1)
{
	if (param_1) {
		mMenuButton->mMouseVisible = false;
		mReplayButton->mMouseVisible = false;
		mReplayDialog->SetMouseVisibility(false);
		mUnk0x1b8++;

		if (GetThunderballApp()->GetDialog(16) != NULL) {
			return;
		}

		if (GetThunderballApp()->GetDialog(12) != NULL) {
			return;
		}

		if (GetThunderballApp()->GetDialog(15) != NULL /* && dialog->mUnk0x17c == NULL */) {
			return;
		}

		if (mApp->mUnk0x77c == 0) {
			mSoundMgr->PauseMusic(true);
			MarkDirty();
			return;
		}
	}
	else {
		mUnk0x1b8--;
		if (mUnk0x1b8 < 0) {
			mUnk0x1b8 = 0;
		}

		if (mUnk0x1b8 == 0) {
			mUnk0x121 = true;
			mSoundMgr->PauseMusic(false);
			mUnk0x1c0 = mUpdateCnt;
			if (mWidgetManager != NULL && mWidgetManager->mMouseIn) {
				MouseMove(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY);
			}
		}
	}

	MarkDirty();
}

// STUB: POPCAPGAME1 0x0040d000
void Board::DoReplayFileDialog(bool param_1, int param_2, bool param_3)
{
	Pause(true);
}

// FUNCTION: POPCAPGAME1 0x00406c10
void Board::CheckIncTip()
{
	if (mUnk0x122) {
		if (mApp->mCurProfile != NULL) {
			mApp->mCurProfile->IncTip(mEndLevelDialog->mUnk0x258);
		}
		mUnk0x122 = false;
	}
}

// FUNCTION: POPCAPGAME1 0x004026f0
void Board::SetSlowMo(bool param_1, int param_2)
{
	mUnk0xc1 = param_1;
	mUnk0xc3 = false;
	mUnk0xc8 = 0;
	mUnk0xc2 = false;
	mUnk0xcc = 0;
	mUnk0xd0 = param_2;
	mUnk0xd4 = 0;
	if (!param_1) {
		if (!mLogicMgr->mUnk0xfa) {
			mLogicMgr->KillSlowMoSound();
		}
		mUnk0x11c = false;
	}
}

// FUNCTION: POPCAPGAME1 0x00406da0
void Board::UpdateTwoPlayerStats()
{
	int dVar4 = 0;

	if (mLogicMgr->mUnk0x174[1] < mLogicMgr->mUnk0x174[0]) {
		mApp->mUnk0x87c++;
		dVar4 = 0;
	}
	else {
		dVar4 = -1;
		if (mLogicMgr->mUnk0x174[0] < mLogicMgr->mUnk0x174[1]) {
			mApp->mUnk0x880++;
			dVar4 = 1;
		}
	}

	if (dVar4 == mApp->mUnk0x894) {
		mApp->mUnk0x898++;
	}
	else {
		mApp->mUnk0x894 = dVar4;
		mApp->mUnk0x898 = 1;
	}

	mApp->mTwoPlayerStats[0].Add(mLogicMgr->mUnk0x248[0]);
	mApp->mTwoPlayerStats[1].Add(mLogicMgr->mUnk0x248[1]);

	if (999999999 < mApp->mUnk0x88c || 999999999 < mApp->mUnk0x890) {
		mApp->mUnk0x88c = 0;
		mApp->mUnk0x890 = 0;
	}

	mApp->mUnk0x88c += mLogicMgr->mUnk0x174[0];
	mApp->mUnk0x890 += mLogicMgr->mUnk0x174[1];
}

// FUNCTION: POPCAPGAME1 0x00402760
void Board::BeginShot()
{
	if (mDebugMgr->mUnk0x4 == 0) {
		if (!mApp->IsScreenSaver()) {
			mApp->SetCursor(CURSOR_POINTER);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00402ab0
void Board::ClearZoom()
{
	mUnk0xf8 = 0;
	mUnk0x104 = 0;
	mUnk0x108 = 0;
	PositionReplayDialog();
}

// FUNCTION: POPCAPGAME1 0x00402ad0
void Board::UpdateMgrs()
{
	if (!mLogicMgr->mUnk0xf5) {
		mAIMgr->Update();
	}

	mDebugMgr->Update();
	mLogicMgr->Update();

	if (!mUnk0xc2) {
		mCharacterMgr->CalcLookPos(this, false);
		mCharacterMgr->Update();
		mEffectMgr->Update(mUnk0xc1);
		mSoundMgr->Update();
	}
	else {
		mCharacterMgr->UpdateSlowMo();
		mSoundMgr->UpdateSounds();
	}

	if (mUnk0xc1) {
		mEffectMgr->UpdateSlowMo(mUnk0xd0 / 1000.0f);
	}

	mFloatingTextMgr->Update();
	mInterfaceMgr->Update();
}

// FUNCTION: POPCAPGAME1 0x00402ba0
void Board::UpdateSlowMo()
{
	if (mUnk0xc1) {
		mUnk0xcc += mUnk0xd0;
		if (mUnk0xcc < 1000) {
			mUnk0xc2 = true;
		}
		else {
			mUnk0xc2 = false;
			mUnk0xcc %= 1000;
		}

		if (!mUnk0xc3) {
			if (0 < mUnk0xc8 && mUnk0xc8-- == 0) {
				mUnk0xc3 = true;
			}
		}
		else {
			mUnk0xd0 += 20;
			if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp102,3739", 900) <= mUnk0xd0 && mUnk0xd0 < ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp103,3739", 0x398) && mLogicMgr->mUnk0xf9) {
				mLogicMgr->DoFeverMissed();
			}
			if (999 < mUnk0xd0) {
				SetSlowMo(false, 250);
			}
		}

		if (mUnk0xd4 != 0) {
			if (mUnk0xd4 < mUnk0xd0) {
				mUnk0xd0 -= mUnk0xd8;
				if (mUnk0xd0 <= mUnk0xd4) {
					mUnk0xd0 = mUnk0xd4;
					mUnk0xd4 = 0;
					return;
				}
			}
			else {
				mUnk0xd0 += mUnk0xd8;
				if (mUnk0xd4 <= mUnk0xd0) {
					mUnk0xd0 = mUnk0xd4;
					mUnk0xd4 = 0;
				}
				if (999 < mUnk0xd0) {
					SetSlowMo(false, 250);
				}
			}
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004073a0
bool Board::IsAltKeyUsed(WPARAM wParam)
{
	if (wParam == 0x65) {
		return true;
	}

	if (EditingLevel()) {
		return mLevelEditor->IsAltKeyUsed(wParam);
	}

	return false;
}

// FUNCTION: POPCAPGAME1 0x00402cf0
void Board::FinishHighScoreEntryDialog(std::string& param_1)
{
	mEndLevelDialog->FinishHighScoreEntryDialog(param_1);
}

// FUNCTION: POPCAPGAME1 0x00406c50
void Board::DrawShadow(Graphics* g, int param_2, int param_3, bool param_4)
{
	g->Translate(param_2, param_3);
	Image* aImage = IMAGE_INT_BACKSHADOW;
	int iVar3 = IMAGE_INT_BACKSHADOW->mWidth;
	int iVar2 = aImage->mHeight - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp25,1834", 0x19);

	Rect local_54 = Rect(0, 0, 0x1e, iVar2);
	Rect local_14 = Rect(0x1e, 0, 0xcd, 0x19);
	Rect local_24 = Rect(0xeb, 0, 0xad, 0x6c);
	Rect local_34 = Rect(0x198, 0, 0xcf, 0x19);
	Rect local_44 = Rect(0x267, 0, iVar3 + -0x267, iVar2);
	Rect local_64 = Rect(0, iVar2, iVar3, aImage->mHeight - iVar2);

	if (!param_4) {
		g->DrawImage(aImage, 0, 0, local_54);
		g->DrawImage(aImage, local_14.mX, local_14.mY, local_14);
		g->DrawImage(aImage, local_24.mX, local_24.mY, local_24);
		g->DrawImage(aImage, local_34.mX, local_34.mY, local_34);
		g->DrawImage(aImage, local_44.mX, local_44.mY, local_44);
	}
	else {
		g->DrawImage(aImage, 0, iVar2, local_64);
	}

	g->Translate(-param_2, -param_3);
}

// FUNCTION: POPCAPGAME1 0x00409020
void Board::MakeShadow(Image* param_1, int param_2, int param_3)
{
	Graphics aGraphics = Graphics(param_1);
	int iVar1 = (param_2 - param_1->mWidth) / 2;
	int iVar2 = (param_3 - param_1->mHeight) / 2;

	int iVar3 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp23,1810", 1) - iVar1;
	int iVar4 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp24,1811", 10) - iVar2;
	DrawShadow(&aGraphics, iVar3 - (param_2 - iVar1 / 2), iVar4 - (param_3 - iVar2 / 2), true);
}

// FUNCTION: POPCAPGAME1 0x004098b0
void Board::SyncColorblind()
{
	for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
		PhysObj* obj = it->get();
		if (obj->GetClass() == 6 && obj->mPegInfo != NULL) {
			Brick* brick = static_cast<Brick*>(obj);
			brick->DeleteImage();
			brick->CreateImage();
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00409aa0
void Board::SetShowBackground(bool param_1)
{
	mUnk0xc0 = param_1;
	for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
		PhysObj* obj = it->get();
		if (obj->mUnk0x27 && obj->mUnk0xb4 != NULL && 400 < obj->mUnk0xb4->mWidth && 400 < obj->mUnk0xb4->mHeight) {
			obj->mUnk0x25 = mUnk0xc0;
			mUnk0xe8 = mUnk0xc0;
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004029c0
bool Board::DoZoom(Graphics* g)
{
	if (0.0f < mUnk0xf8 && g->mIs3D && mUnk0x11d) {
		float fVar1 = mUnk0xf8;
		SexyTransform2D aTransform;
		fVar1 *= ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp66,2994", 1.0f) + 1.0f;
		aTransform.Translate(-(float) mUnk0xfc, -(float) mUnk0x100);
		aTransform.Scale(fVar1, fVar1);
		aTransform.Translate((float) mUnk0xfc, (float) mUnk0x100);
		mApp->mDDInterface->mD3DInterface->PushTransform(aTransform);
		return true;
	}
	return false;
}

// STUB: POPCAPGAME1 0x00420dd0
void Board::CheckTrophyAccomplishments()
{
	if (mApp->mCurProfile != NULL && mUnk0x128 != NULL && mUnk0xb4 != DEMO) {
		if ((mUnk0x128->mUnk0x74 == 0 && mUnk0x128->mUnk0x6c < 2) && (mUnk0x128->mUnk0x88.empty() && mDebugMgr->mUnk0x20 == 0) || mDebugMgr->mUnk0x21 != 0) {
			mApp->mCurProfile->CheckTrophyTopScore(mUnk0x128->mId, mLogicMgr->mUnk0x174[0]);
		}

		if (mEndLevelDialog->mUnk0x180 == 6) {
			mApp->mCurProfile->AwardTrophy(mUnk0x128->mId);
			mUnk0x128->mUnk0x60 = 1;
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00409920
void Board::CheckForBackground()
{
	mInterfaceMgr->SyncStageNum();
	for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
		PhysObj* obj = it->get();
		if (obj->mUnk0x27 && obj->mUnk0xb4 != NULL && 400 < obj->mUnk0xb4->mWidth && 400 < obj->mUnk0xb4->mHeight) {
			mUnk0xe8 = mUnk0xc0;
			obj->mUnk0x25 = mUnk0xc0;
			if (!obj->mUnk0x2f) {
				size_t uVar3 = obj->mUnk0x94.find("levels/");
				if (uVar3 != std::string::npos) {
					SexyVector2 aCenter = obj->GetCenter();
					MakeShadow(obj->mUnk0xb4, aCenter.x, aCenter.y);
					obj->mUnk0xb4->mD3DFlags |= 0x8;
				}
			}
		}
	}
}

// STUB: POPCAPGAME1 0x00409b40
void Board::CheckExploderForFever(PhysObj* param_1)
{
}

// STUB: POPCAPGAME1 0x0040ad10
void Board::UpdateZoom()
{
}

// FUNCTION: POPCAPGAME1 0x00406a80
void Board::CalcEndLevelDialog()
{
	bool cVar2 = mLogicMgr->BeatLevel();
	if (mUnk0x128 != NULL && 0 < mUnk0x128->mUnk0x70) {
		int iVar3 = 0;
		if (mUnk0x128->mUnk0x78.empty()) {
			iVar3 = mUnk0x128->mUnk0x78.size();
		}
		if (iVar3 - 1 <= mUnk0xf0) {
			cVar2 = mUnk0x128->mUnk0x70 < mLogicMgr->mUnk0x174[0];
		}
	}

	if (mUnk0xb4 == 1) {
		mEndLevelDialog->mUnk0x180 = cVar2 ? 0 : 2;
	}
	else if (mUnk0xb4 != 4 || mUnk0x128 == NULL) {
		mEndLevelDialog->mUnk0x180 = 1;
	}
	else if (!mUnk0x128->mUnk0x74) {
		if (mUnk0xf0 < mUnk0x128->mUnk0x78.size()) {
			mEndLevelDialog->mUnk0x180 = 4;
		}
	}
	else if (cVar2) {
		if (mUnk0x128->mUnk0x78.size() <= mUnk0xf0) {
			RecordTrophyResult(true);
			mEndLevelDialog->mUnk0x180 = 6;
		}
		else {
			mEndLevelDialog->mUnk0x180 = 5;
		}
	}
	else if (mUnk0xdc < 1) {
		RecordTrophyResult(false);
		mEndLevelDialog->mUnk0x180 = 2;
	}
	else {
		mEndLevelDialog->mUnk0x180 = 3;
	}
}

// STUB: POPCAPGAME1 0x00422640
void Board::PlayMusic()
{
}

// FUNCTION: POPCAPGAME1 0x0040cf70
void Board::DeleteReplays(bool param_1)
{
	if (!param_1) {
		if (mUnk0x188 != NULL) {
			delete mUnk0x188;
		}
		mUnk0x188 = NULL;
	}

	if (mUnk0x18c != NULL) {
		delete mUnk0x18c;
	}
	mUnk0x18c = NULL;

	if (0 < mUnk0x174.size()) {
		for (int i = 0; i < mUnk0x174.size(); i++) {
			delete mUnk0x174[i];
		}
	}
	mUnk0x174.clear();
}

// FUNCTION: POPCAPGAME1 0x00420920
bool Board::LoadReplayFile(const std::string& param_1)
{
	Buffer aBuffer = Buffer();
	bool uVar2 = mApp->ReadBufferFromFile(param_1, &aBuffer, true);
	if (uVar2) {
		DeleteReplays(true);
		DataReader aReader = DataReader();
		aReader.OpenMemory((void*) aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
		ulong uVar5 = aReader.ReadLong();
		if (uVar5 < 50) {
			DataWriter* aWriter = new DataWriter();
			aWriter->OpenMemory(aBuffer.GetDataLen());
			aWriter->WriteBytes((void*) aBuffer.GetDataPtr(), aBuffer.GetDataLen());
			mUnk0x174.push_back(aWriter);
			return true;
		}

		uVar5 = aReader.ReadShort();
		int i = 0;
		if (uVar5 != 0) {
			while (i != uVar5) {
				ulong uVar6 = aReader.ReadLong();

				if (!aReader.CanReadBytes(uVar6)) {
					return 0;
				}

				DataWriter* aWriter = new DataWriter();
				aWriter->OpenMemory(uVar6);

				void* sourceBuffer = aReader.ReadBytesFromMem(uVar6);
				aWriter->WriteBytes(sourceBuffer, uVar6);

				mUnk0x174.push_back(aWriter);

				i++;
			}
		}
	}
	return true;
}

// STUB: POPCAPGAME1 0x0040d8e0
PhysObj* Board::FindObj(PhysObj* param_1, bool param_2)
{
	return NULL;
}

// FUNCTION: POPCAPGAME1 0x004090d0
void Board::Reload()
{
	SmartPtr<Ball> aBall = new Ball(false);

	if (!mLogicMgr->mUnk0x69) {
		if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp101,3680", false)) {
			aBall->SetHat(true, true);
		}
	}
	mGun->Reload(aBall);
}

// FUNCTION: POPCAPGAME1 0x0040d7d0
void Board::Clear(bool param_1)
{
	GetThunderballApp()->mMusicInterface->StopMusic(0);
	mAIMgr->Clear();
	GetImageMgr()->Clear();
	mCollisionMgr->Clear();
	mDebugMgr->Clear();
	mEffectMgr->Clear();
	mFloatingTextMgr->Clear();
	mInterfaceMgr->Clear();
	mSoundMgr->Clear();
	mGun->Clear();
	mLogicMgr->Clear(param_1, false);
	mCharacterMgr->Clear(false);
	mCharacterMgr->CalcLookPos(this, true);
	mUnk0x190.clear();
	mUnk0x19c.clear();
	mUnk0x1d4.erase();
	PhysObj::gCurSortId = 0;
	mUnk0xe4 = 0;
	mUnk0xe8 = false;
	mUnk0xe9 = false;
	mUnk0xc4 = false;
	SetSlowMo(false, 250);
	DeleteReplays(false);
}

// FUNCTION: POPCAPGAME1 0x00421070
void Board::AddObj(PhysObj* param_1, std::list<Sexy::SmartPtr<PhysObj>>::iterator param_2)
{
	SmartPtr<PhysObj> aSmartPtr = param_1;
	mUnk0x190.insert(param_2, aSmartPtr);

	mCollisionMgr->AddObj(param_1);
	if (param_1->mPhysType == PHYS_BALL && static_cast<Ball*>(param_1)->mUnk0x18c) {
		int iVar1 = 0;

		for (std::list<SmartPtr<Ball>>::iterator it = mUnk0x19c.begin(); it != mUnk0x19c.end(); ++it) {
			int iVar2 = it->get()->mUnk0xe8;
			if (iVar2 < 2) {
				iVar1 |= (1 << iVar2);
			}
		}

		for (int i = 0; i < 2; i++) {
			if ((iVar1 & (1 << i)) == 0) {
				static_cast<Ball*>(param_1)->mUnk0xe8 = i;
				break;
			}
		}

		mUnk0x19c.insert(mUnk0x19c.end(), static_cast<Ball*>(param_1));
	}

	param_1->AddedToGame();
}

// FUNCTION: POPCAPGAME1 0x00422a90
void Board::AddObj(PhysObj* param_1)
{
	AddObj(param_1, mUnk0x190.end());
}

// STUB: POPCAPGAME1 0x0040fed0
void Board::RemoveObj(PhysObj* param_1)
{
}

// FUNCTION: POPCAPGAME1 0x00410120
void Board::KillAllBalls()
{
	for (std::list<SmartPtr<Ball>>::iterator it = mUnk0x19c.begin(); it != mUnk0x19c.end(); ++it) {
		Ball* aBall = it->get();
		if (!aBall->mUnk0x140) {
			RemoveObj(aBall);
		}
	}
}

// STUB: POPCAPGAME1 0x00409d50
bool Board::CheckForFever(Ball* param_1)
{
	return false;
}

// FUNCTION: POPCAPGAME1 0x00410ae0
void Board::UpdateObjects(bool param_1)
{
	mLogicMgr->GetGoalPegsLeft();

	if (!mUnk0xc2) {
		if (mUnk0xc1) {
			mSlowMoPending = true;
		}

		for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
			it->get()->Update();
		}

		if (param_1 && mLogicMgr->mUnk0x4 == 2) {
			return;
		}

		mGun->Update();
		mCollisionMgr->Update(true);

		bool bVar3 = false;
		if (mLogicMgr->mUnk0xf9) {
			int iVar6 = mLogicMgr->mUnk0x1c4[mLogicMgr->mUnk0x128];
			int iVar5 = mLogicMgr->GetGoalPegsLeft();

			if (iVar5 == 1) {
				bVar3 = true;
			}
			else if (iVar6 == 9) {
				if (mLogicMgr->mUnk0xfb && mLogicMgr->mUnk0x358.size() == 1 && mLogicMgr->mUnk0x364.size() == 1) {
					bVar3 = true;
				}
			}
			else if (iVar6 == 5) {
				if (mLogicMgr->GetGoalPegsLeft() <= ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp100,3619", 5)) {
					bVar3 = true;
				}
			}
		}

		for (std::list<SmartPtr<Ball>>::iterator it = mUnk0x19c.begin(); it != mUnk0x19c.end(); ++it) {
			Ball* aBall = it->get();
			if (!aBall->mUnk0x141) {
				aBall->DoNonCollideUpdate();
			}

			if ((float) (mUnk0x1b4 + 10) < aBall->mCenterY - aBall->mRadius || (float) (mUnk0x1b0 + 10) < aBall->mCenterX - aBall->mRadius || aBall->mRadius + aBall->mCenterX < -10.0f || aBall->mRadius + aBall->mCenterY < -10.0f) {
				RemoveObj(aBall);
			}
			else if (bVar3 && (int) mUnk0x19c.size() < 4 && CheckForFever(aBall)) {
				bVar3 = false;
				if (!mUnk0xc1) {
					mLogicMgr->DoFeverSlow();
				}
				else if (mUnk0x104 < 20) {
					mUnk0x104 = 20;
				}
			}
		}

		if (!mUnk0xc1) {
			mLogicMgr->CheckCollisions();
			return;
		}

		mSlowMoPending = false;
	}

	if (mUnk0xc1) {
		for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
			it->get()->UpdateSlowMo(mUnk0xd0 / 1000.0f);
		}
	}

	mLogicMgr->CheckCollisions();
}

// FUNCTION: POPCAPGAME1 0x00424fd0
void Board::CreateLayers()
{
	mUnk0x204.resize(0, 0);
	mUnk0x1f4.resize(0, 0);
	mUnk0x214.resize(0, 0);
	mUnk0x224.resize(0, 0);
	mUnk0x234.resize(0, 0);
	mUnk0x244.resize(0, 0);

	std::map<float, PhysObj*> aMap;

	for (std::list<SmartPtr<PhysObj>>::iterator it = mUnk0x190.begin(); it != mUnk0x190.end(); ++it) {
		PhysObj* obj = it->get();
		if (obj->mPegInfo != NULL && (obj->mPegInfo->mUnk0x18 != 0 || obj->mPegInfo->mUnk0x20 != 0 || obj->mPegInfo->mPegType == SCORE || obj->mPegInfo->mPegType == POWERUP)) {
			mUnk0x244.push_back(obj);
		}

		if (obj->mUnk0x25) {
			if (!obj->mUnk0x27) {
				mUnk0x204.push_back(obj);

				if (!obj->mUnk0x28 && !obj->mUnk0x2c) {
					if (obj->mPhysType != PHYS_BALL) {
						mUnk0x214.push_back(obj);
					}
				}
				else if (obj->mUnk0x2c) {
					aMap[obj->GetYPos()] = obj;
				}
				else {
					if (!obj->mUnk0x29) {
						mUnk0x224.push_back(obj);
					}
					else {
						mUnk0x234.push_back(obj);
					}
				}
			}
			else {
				mUnk0x224.push_back(obj);
			}
		}
	}

	for (std::map<float, PhysObj*>::iterator it = aMap.begin(); it != aMap.end(); ++it) {
		mUnk0x214.push_back(it->second);
	}
}

// STUB: POPCAPGAME1 0x0040ac40
void Board::InitEndLevelDialog(int param_1, bool param_2)
{
}

// STUB: POPCAPGAME1 0x0040f400
void Board::SyncCharacterOptions(bool param_1)
{
}

// STUB: POPCAPGAME1 0x0041e910
void Board::DoStageDialog(bool param_1)
{
}

// TEMPLATE: POPCAPGAME1 0x00422330
//  Sexy::DataSync_SyncSTLListImplSimple<std::list<Sexy::SmartPtr<Sexy::PhysObj>,std::allocator<Sexy::SmartPtr<Sexy::PhysObj> > >,Sexy::DataSyncFunc_SyncSmartPtrFactory<Sexy::PhysObj> >

// TEMPLATE: POPCAPGAME1 0x00408ea0
// Sexy::DataSyncFunc_AllocStack<Sexy::SmartPtr<Sexy::PhysObj> >::Alloc

// TEMPLATE: POPCAPGAME1 0x004067c0
// Sexy::DataSync_SyncRefCountFactory<Sexy::PhysObj>

// TEMPLATE: POPCAPGAME1 0x00408df0
// Sexy::DataSync_SyncSmartPtrFactory<Sexy::PhysObj>

// TEMPLATE: POPCAPGAME1 0x0040d420
// std::list<Sexy::SmartPtr<Sexy::Ball>,std::allocator<Sexy::SmartPtr<Sexy::Ball> > >::clear

// TEMPLATE: POPCAPGAME1 0x0040ab00
// std::list<Sexy::SmartPtr<Sexy::Ball>,std::allocator<Sexy::SmartPtr<Sexy::Ball> > >::_Buynode

// TEMPLATE: POPCAPGAME1 0x0040e1c0
// std::list<Sexy::SmartPtr<Sexy::PhysObj>,std::allocator<Sexy::SmartPtr<Sexy::PhysObj> > >::_Incsize

// TEMPLATE: POPCAPGAME1 0x004204c0
// Sexy::DataSync_SyncSTLListImpl<std::list<Sexy::SmartPtr<Sexy::PhysObj>,std::allocator<Sexy::SmartPtr<Sexy::PhysObj> > >,Sexy::DataSyncFunc_SyncSmartPtrFactory<Sexy::PhysObj>,Sexy::DataSyncFunc_AllocStack<Sexy::SmartPtr<Sexy::PhysObj> > >

// FUNCTION: POPCAPGAME1 0x004227c0
bool Board::LoadLevelBase(std::string& param_1, std::list<Sexy::SmartPtr<PhysObj>>& param_2, bool param_3)
{
	OutputDebugStringA(param_1.c_str());
	Buffer aBuffer = Buffer();
	if (!GetThunderballApp()->ReadBufferFromFile(param_1, &aBuffer, false)) {
		return param_3;
	}

	try {
		DataSync aSync = DataSync();
		DataReader* aReader = aSync.StartReadMemory((void*) aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
		aSync.mVersion = aReader->ReadLong();
		if (0x42 < aSync.mVersion) {
			throw DataReaderException("Save game version is too new.");
		}

		PhysObj::mSyncType = aReader->ReadBool();
		DataSync_SyncSTLListImplSimple(aSync, param_2, DataSyncFunc_SyncSmartPtrFactory<PhysObj>());
		aSync.SyncPointers();
		return true;
	}
	catch (DataReaderException& e) {
		Clear(true);
		std::string aMessage = e.what;

		if (aMessage.empty()) {
			if (param_3) {
				aMessage = "Invalid _base Level";
			}
			else {
				aMessage = "Invalid Save Game";
			}
		}

		mApp->DoDialogScroll(0x11, true, "Load Error", aMessage, "Ok", 3);
		Clear(true);
		return false;
	}
}

// STUB: POPCAPGAME1 0x0040fd90
void Board::ChangeHighScore(HighScoreEntry* param_1)
{
}

// STUB: POPCAPGAME1 0x00420b50
void Board::SubmitHighScore()
{
}

// STUB: POPCAPGAME1 0x00420e80
void Board::CheckClearAccomplishment()
{
}

// STUB: POPCAPGAME1 0x00427f20
void Board::DoLevelDone()
{
}

// FUNCTION: POPCAPGAME1 0x0040f980
void Board::SyncModeOptions()
{
	if (mUnk0xb4 == UNKNOWN_0) {
		return;
	}

	if (mUnk0xb4 == UNKNOWN_5) {
		mUnk0xc5 = true;
		mLogicMgr->mUnk0xf5 = 1;
		mReplayDialog->SetMode(true, false, true);
		return;
	}

	if (mUnk0xb4 == DEMO) {
		int local_38;
		int local_34 = -1;
		int dVar10 = mApp->mMaxStage;
		int dVar11 = mApp->mMaxLevel;
		if (!mApp->IsScreenSaver() && mApp->mCurProfile != NULL) {
			dVar11 = mApp->mCurProfile->mUnk0x28;
			dVar10 = mApp->mCurProfile->mUnk0x2c;
		}

		mApp->mStageMgr->GetRandomLevel(dVar11, dVar10, &local_38, &local_34, false, 10, true);

		StageInfo* aStageInfo = mApp->mStageMgr->GetStageInfo(local_34);
		if (aStageInfo == NULL) {
			return;
		}

		LevelInfo* aLevelInfo = aStageInfo->GetLevelInfo(local_38);
		if (aLevelInfo == 0) {
			return;
		}

		mUnk0x1d4 = "levels/" + aLevelInfo->mUnk0x14 + ".dat";
		return;
	}

	if (mUnk0xb4 == CHALLENGE) {
		mUnk0x128 = mApp->mTrophyMgr->GetTrophyInfoById(mApp->mUnk0x76c);

		if (mUnk0x128 == NULL || mUnk0xf0 < 0 || mUnk0xf0 >= mUnk0x128->mUnk0x78.size()) {
			mApp->mGameMode = UNKNOWN_0;
			mUnk0xb4 = UNKNOWN_0;
			return;
		}

		mLogicMgr->mUnk0x124 = false;
		mLogicMgr->mUnk0x244[1] = false;
		mLogicMgr->mUnk0x244[0] = false;

		std::string aLevelName = mUnk0x128->mUnk0x78[mUnk0xf0];

		if (StrPrefixNoCase(aLevelName.c_str(), "rand", 10000000)) {
			if (mUnk0xf0 == 0) {
				mApp->mStageMgr->ResetLastUseTimes();
			}

			bool isRand = (_stricmp(aLevelName.c_str(), "rand2") == 0);

			LevelInfo* aRandomLevel = mApp->mStageMgr->GetRandomLevel(mApp->mCurProfile, isRand, 10);
			if (aRandomLevel != 0) {
				aLevelName = aRandomLevel->mUnk0x14;
			}

			mUnk0x1d4 = "levels/" + aLevelName + ".dat";

			SyncCharacterOptions(true);
		}
		else if (_stricmp(aLevelName.c_str(), "pick") == 0) {
			LevelInfo* aLevelInfo = mApp->GetCurLevelInfo();
			if (aLevelInfo != 0) {
				aLevelName = aLevelInfo->mUnk0x14;
			}

			mUnk0x1d4 = "levels/" + aLevelName + ".dat";

			SyncCharacterOptions(true);
		}
		return;
	}

	LevelInfo* aLevelInfo = mApp->GetCurLevelInfo();
	if (aLevelInfo == NULL) {
		return;
	}

	if (!mUnk0x123) {
		mUnk0x1d4 = "levels/" + aLevelInfo->mUnk0x14 + ".dat";
	}

	mLogicMgr->mUnk0x124 = false;
	mLogicMgr->mUnk0x244[1] = false;
	mLogicMgr->mUnk0x244[0] = false;
	mLogicMgr->mUnk0x124 = (mUnk0xb4 == DUEL);

	SyncCharacterOptions(true);
}

// STUB: POPCAPGAME1 0x00424090
void Board::SyncState(DataSync& theSync)
{
}

// STUB: POPCAPGAME1 0x00424a70
bool Board::SetSyncPoint(DataWriter* param_1, bool param_2)
{
	return false;
}

// FUNCTION: POPCAPGAME1 0x00424c50
void Board::EndReplay()
{
	if (mUnk0x188 != NULL) {
		SetSyncPoint(mUnk0x188, false);
		delete mUnk0x188;
		mUnk0x188 = NULL;
		if (mUnk0xc5) {
			return;
		}
		mLogicMgr->mUnk0xf5 = false;
	}
	else if (mLogicMgr->mUnk0xf5) {
		mLogicMgr->mUnk0xf5 = false;
		if (mLogicMgr->mUnk0x4 == 0) {
			mLogicMgr->BeginTurn(false);
		}
	}

	if (!mUnk0xc5) {
		if (mReplayDialog->mWidgetManager != NULL) {
			mReplayDialog->DoScrollOff(false);
			mReplayDialog->mUnk0x15C = 1;
			mReplayDialog->mUnk0x150 = ModVal(
										   0,
										   "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp15,849",
										   10
									   ) +
									   mHeight - IMAGE_DLG_REPLAYTOP->mHeight;
			mInterfaceMgr->mUnk0xf0 = 0;
		}
		if (mEndLevelDialog->mWidgetManager != NULL) {
			mEndLevelDialog->SetVisible(true);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00427e50
bool Board::NeedSaveGame()
{
	EndReplay();
	if (!mUnk0x120) {
		return false;
	}

	if (mLogicMgr->mUnk0x4 == 5) {
		if (mUnk0xb4 != GameMode::CHALLENGE || mUnk0x128 == NULL) {
			return false;
		}

		int aMode = mEndLevelDialog->mUnk0x180;
		if (aMode == 0) {
			return true;
		}
		if (aMode <= 2) {
			return false;
		}
		if (aMode > 5) {
			return false;
		}
		return true;
	}

	if (mApp->mCurProfile == NULL) {
		return false;
	}

	if (mUnk0xb4 == GameMode::ADVENTURE) {
		return true;
	}
	if (mUnk0xb4 == GameMode::QUICK_PLAY) {
		return mLogicMgr->mUnk0x174[0] > 0;
	}
	if (mUnk0xb4 == GameMode::CHALLENGE) {
		return mUnk0xf0 > 0 || mLogicMgr->mUnk0x174[0] > 0;
	}
	if (mUnk0xb4 == GameMode::DUEL) {
		return mLogicMgr->mUnk0x174[0] > 0 || mLogicMgr->mUnk0x174[1] > 0;
	}
	return false;
}

// FUNCTION: POPCAPGAME1 0x004249c0
DataWriter* Board::GetSyncPoint()
{
	DataWriter* aWriter = new DataWriter();
	aWriter->OpenMemory(32);
	DataSync aSync(*aWriter);
	SyncState(aSync);
	aSync.SyncPointers();
	return aWriter;
}

// FUNCTION: POPCAPGAME1 0x00424d40
void Board::ShowReplay(int param_1, bool param_2)
{
	if (-1 < param_1 || -1 < mUnk0x174.size() && param_1 < mUnk0x174.size()) {
		DataWriter* aReplay = mUnk0x174.front();
		if (aReplay != NULL) {
			if (mUnk0x188 == NULL) {
				mUnk0x188 = GetSyncPoint();
				if (mLogicMgr->mUnk0x4 == 2) {
					mLogicMgr->WriteClickTimes();
				}
			}

			if (SetSyncPoint(aReplay, true)) {
				if (param_2) {
					if (mUnk0x188 != NULL) {
						delete mUnk0x188;
					}
					mUnk0x188 = NULL;
					mWidgetManager->RemoveWidget(mEndLevelDialog);
					RemoveSlotMachineDialog();
					KillAllBalls();
					mLogicMgr->IncNumBalls(1, 0, true);
					mLogicMgr->BeginTurn2();
					mLogicMgr->mUnk0x248[mLogicMgr->mUnk0x128].mUnk0x0--;
					if (0 < mLogicMgr->mZenBallCount[mLogicMgr->mUnk0x128]) {
						mGun->mUnk0x1a2 = false;
						mGun->SetDoBouncyGuide(0 < mLogicMgr->mUnk0x1dc[mLogicMgr->mUnk0x128]);
						mCharacterMgr->SetYinYangEye(true);
					}
					mFloatingTextMgr->Clear();
					mEffectMgr->Clear();
					mSoundMgr->Clear();
				}
				else {
					mUnk0xe4 = 50;
					mEndLevelDialog->SetVisible(false);
					ShowReplayDialog();
				}
			}
			else {
				DeleteReplays(true);
				Pause(true);
				mApp->DoDialogScroll(34, true, "Replay Load Error", "There was an error loading the replay.", "Ok", 3);
				if (mUnk0xc5) {
					EndReplay();
				}
			}
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00424be0
void Board::GetReplayPoint()
{
	DataWriter* aWriter = GetSyncPoint();
	mUnk0x174.push_back(aWriter);
	if (mUnk0x174.size() >= 50) {
		delete mUnk0x174.front();
		mUnk0x174.pop_front();
	}
}

// FUNCTION: POPCAPGAME1 0x00424860
bool Board::LoadGame(Buffer* param_1)
{
	DataSync aSync;
	aSync.StartReadMemory((void*) param_1->GetDataPtr(), param_1->GetDataLen(), false);
	SyncState(aSync);
	if (mUnk0xb4 == 1 && mLogicMgr->mUnk0x248 == NULL) {
		mUnk0xf4 = 1;
		mGun->Clear();
		mEffectMgr->Clear();
		mFloatingTextMgr->Clear();
		mInterfaceMgr->Clear();
		mSoundMgr->Clear();
		mLogicMgr->ReInitLevel();
	}
	else if (mLogicMgr->mUnk0x4 == 9) {
		DoCharacterDialog(false);
	}

	mInterfaceMgr->UpdateHighScore(false);
	PlayMusic();
	return true;
}

// FUNCTION: POPCAPGAME1 0x00427d60
void Board::SaveGame()
{
	EndReplay();
	mUnk0x122 = false;
	if (mApp->mCurProfile != NULL) {
		std::string aFileName = mApp->mCurProfile->GetSavedGameName(mApp->mGameMode);
		if (!aFileName.empty()) {
			DataSync aSync;
			aSync.StartWriteMemory(32);
			SyncState(aSync);
			mApp->WriteBytesToFile(aFileName, aSync.mWriter->mMemoryHandle, aSync.mWriter->mMemoryLength);
		}
	}
}

// STUB: POPCAPGAME1 0x004101a0
void Board::MakeThumbnail()
{
}

// FUNCTION: POPCAPGAME1 0x0041ea50
void Board::SetupLevel()
{
	mUnk0x1c4 = 0;
	bool local_28 = true;
	if (mUnk0x128 != NULL) {
		if (mUnk0xec == 1) {
			if (mUnk0x128->mUnk0x68 < 1) {
				mLogicMgr->mUnk0x130 = 25;
			}
			else {
				mLogicMgr->mUnk0x130 = mUnk0x128->mUnk0x68;
			}

			if (mUnk0x128->mUnk0x6c < 1) {
				mUnk0xdc = 1;
			}
			else {
				mUnk0xdc = mUnk0x128->mUnk0x6c;
			}
		}

		if (mUnk0x128->mUnk0x64 == 0) {
			int dVar2;
			if (!mLogicMgr->mUnk0x124) {
				dVar2 = 10;
			}
			else {
				dVar2 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp22,1658", 6);
			}

			mLogicMgr->mUnk0x17c[1] = dVar2;
			mLogicMgr->mUnk0x17c[0] = dVar2;
		}
		else if (mUnk0xec == 1) {
			mLogicMgr->mUnk0x17c[0] = mUnk0x128->mUnk0x64;
		}
		else if (mLogicMgr->mUnk0x17c[0] < 1) {
			mLogicMgr->mUnk0x17c[0] = 1;
		}

		if (mUnk0xec == 1 || mUnk0x128->mUnk0x74 != 0) {
			mLogicMgr->mUnk0x174[1] = 0;
			mLogicMgr->mUnk0x174[0] = 0;
		}

		mLogicMgr->mUnk0xfb = mUnk0x128->mUnk0x75;
		local_28 = false;
	}

	mLogicMgr->InitLevel(local_28, true, false);
	mInterfaceMgr->InitLevel();
	mDebugMgr->InitLevel();
	if (mGun->mAngle != mGun->mTargetAngle) {
		mGun->SetAngle(mGun->mTargetAngle, true);
	}

	mCharacterMgr->Resync();
	mInterfaceMgr->SyncStageNum();
	if (mApp->mCurProfile != NULL && !mLogicMgr->mUnk0x124) {
		std::string aFileName = GetFileName(mUnk0x1d4);
		std::set<std::string, Sexy::StringLessNoCase>::iterator it = mApp->mCurProfile->mUnk0x118.find(aFileName);
		if (it != mApp->mCurProfile->mUnk0x118.end()) {
			mUnk0xc7 = true;
		}
	}

	MakeThumbnail();
}

// STUB: POPCAPGAME1 0x00429d10
void Board::LoadLevel2(std::string& param_1)
{
	std::string aLevelName;
	if (param_1.empty()) {
		SexyFileDialog aFileDialog;
		aFileDialog.SetRegKey("SOFTWARE\\" + GetThunderballApp()->mRegKey, "LevelFile", true);
		aFileDialog.SetInitialDir("levels", true);
		aFileDialog.AddFilter("*.dat", "*.dat");
		aFileDialog.SetTitle("Load Level");
		aFileDialog.SetNoChangeDir(true);
		if (!aFileDialog.DoDialog(NULL)) {
			return;
		}
		aLevelName = aFileDialog.GetFile();
		if (aLevelName.find(".") == std::string::npos) {
			aLevelName += ".dat";
		}
	}
	else {
		aLevelName = param_1;
	}

	if (EditingLevel()) {
		mLevelEditor->DoAutoSave(false);
	}

	mUnk0xe9 = true;
	Clear(false);
	mUnk0x1d4 = "";

	std::string aFilePath = GetFileName(aLevelName);
	std::list<Sexy::SmartPtr<Sexy::PhysObj>> anObjList1;
	std::list<Sexy::SmartPtr<Sexy::PhysObj>> anObjList2;

	if (!LoadLevelBase(aLevelName, anObjList2, false)) {
		Clear(true);
		anObjList2.clear();
	}

	if (aFilePath[0] == '_') {
		mUnk0xb8 = true;
	}
	else {
		std::string aBasePath = "levels/_base.dat";
		if (!LoadLevelBase(aBasePath, anObjList1, true)) {
			Clear(true);
		}
	}

	for (std::list<Sexy::SmartPtr<Sexy::PhysObj>>::iterator it = anObjList1.begin(); it != anObjList1.end(); ++it) {
		Sexy::PhysObj* anObj = it->get();
		anObj->mUnk0x2a = true;
		AddObj(anObj);
	}

	if (!mUnk0xc4) {
		std::string anImagePath = "levels/" + GetFileName(aFilePath, true);
		bool local_139 = false;
		Image* aLevelImage = GetImageMgr()->GetImage(anImagePath, &local_139, true);
		if (!mUnk0x123) {
			if (aLevelImage == NULL) {
				MemoryImage* aMemoryImage = new MemoryImage();
				aMemoryImage->Create(646, 543);
				Graphics aG(aMemoryImage);

				float local_158;
				float local_19c;
				float local_154;
				float local_190;
				float local_144;
				float local_14c;

				if (mUnk0x124 == 1) {
					local_158 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp26,1936", 30);
					local_19c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp27,1936", 0.2f);
					local_154 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp28,1937", 0);
					local_190 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp29,1937", -0.0f);
					local_144 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp30,1938", 0);
					local_14c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp31,1938", -0.1f);
				}
				else if (mUnk0x124 == 2) {
					local_158 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp32,1943", 0);
					local_19c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp33,1943", -0.0f);
					local_154 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp34,1944", 160);
					local_190 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp35,1944", -0.1f);
					local_144 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp36,1945", 160);
					local_14c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp37,1945", -0.2f);
				}
				else if (mUnk0x124 == 3) {
					local_158 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp38,1949", 90);
					local_19c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp39,1949", -0.1);
					local_154 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp40,1950", 120);
					local_190 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp41,1950", -0.1);
					local_144 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp42,1951", 120);
					local_14c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp43,1951", -0.2);
				}
				else {
					local_158 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp44,1955", 0);
					local_19c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp45,1955", 0.0f);
					local_154 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp46,1956", 0);
					local_190 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp47,1956", 0.0f);
					local_144 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp48,1957", 120);
					local_14c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp49,1957", -0.2f);
				}

				for (int i = 0; i < aMemoryImage->mWidth; i++) {
					int iVar13 = (i * local_144 + local_158);
					if (iVar13 < 0) {
						iVar13 = 0;
					}
					else if (255 < iVar13) {
						iVar13 = 255;
					}
					int iVar9 = (i * local_190 + local_158);
					if (iVar9 < 0) {
						iVar9 = 0;
					}
					else if (255 < iVar9) {
						iVar9 = 255;
					}
					int iVar11 = (i * local_14c + local_158);
					if (iVar11 < 0) {
						iVar11 = 0;
					}
					else if (255 < iVar11) {
						iVar11 = 255;
					}

					aG.SetColor(Color(iVar13, iVar9, iVar11));
					aG.FillRect(0, i, aMemoryImage->mHeight, 1);
				}

				GetImageMgr()->PutImage(&anImagePath, aMemoryImage, true);
				local_139 = false;
			}

			Sexy::SmartPtr<Poly> aPoly = new Poly();
			aPoly->mUnk0x94 = anImagePath;
			aPoly->LoadImage();
			aPoly->mUnk0x24 = false;
			aPoly->mUnk0x27 = true;
			aPoly->mUnk0x2f = local_139;
			if (aPoly->mUnk0xb4 != NULL) {
				mUnk0x170 = aPoly->mUnk0xb4;
				aPoly->InitFromRect(0.0f, 0.0f, aPoly->mUnk0xb4->mWidth, aPoly->mUnk0xb4->mHeight);
				aPoly->mUnk0x134 = -1;

				float local_14c;
				float local_150;

				if (aPoly->mUnk0xb4->mWidth == 646 && aPoly->mUnk0xb4->mHeight == 543) {
					mUnk0xe9 = false;
					local_14c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp50,1994", 325);
					local_150 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp51,1995", 284);
				}
				else {
					local_14c = 400 - mUnk0x1a8;
					local_150 = 300 - mUnk0x1ac;
				}
				aPoly->SetPos(local_14c, local_150);
			}
			aPoly->mUnk0x2a = true;
			AddObj(aPoly);
		}
	}

	for (std::list<Sexy::SmartPtr<Sexy::PhysObj>>::iterator it = anObjList2.begin(); it != anObjList2.end(); ++it) {
		Sexy::PhysObj* anObj = it->get();
		anObj->mUnk0x2a = false;
		AddObj(anObj);
	}

	mUnk0x1d4.clear();
	if (mApp->mGameMode == UNKNOWN_0) {
		std::string aTitle = GetFileName(mUnk0x1d4);
		SetAppTitle(aTitle);
	}
	else {
		std::string aTitle = "";
		SetAppTitle(aTitle);
	}

	SetupLevel();
	GetThunderballApp()->ClearUpdateBacklog(false);
	/*  if (local_140[0] != '\0') {
		(this_04->mApp->SexyApp).mGameMode = 0_UNKNOWN;
		this_04->mbr_0xb4 = 0;
	}*/
	CheckForBackground();
}

// FUNCTION: POPCAPGAME1 0x0042aae0
void Board::LoadLevel(std::string& param_1)
{
	mGenImageOnLoad = false;
	LoadLevel2(param_1);
	mGenImageOnLoad = true;
}

// FUNCTION: POPCAPGAME1 0x0042da00
void Board::Reset()
{
	SubmitTotalStats();
	CheckIncTip();
	mUnk0xb4 = mApp->mGameMode;
	mUnk0xf8 = 0;
	mUnk0xec++;
	mUnk0xf4++;
	mUnk0x104 = 0;
	mUnk0x108 = 0;
	mUnk0x10c = 0;
	mUnk0x110 = false;
	mUnk0x11c = 0;
	mUnk0x120 = true;
	mUnk0x12c = 0;

	if (mApp->mCurProfile != NULL && mApp->mGameMode == ADVENTURE) {
		mApp->mCurProfile->mUnk0x208++;
		if (1 < mApp->mCurProfile->mUnk0x208) {
			mApp->mCurProfile->mUnk0x20c++;
		}
		mApp->mCurProfile->mUnk0xec = true;
	}

	mUnk0xea = false;
	mUnk0xc7 = false;
	mUnk0x11f = 0;

	mApp->KillDialog(1);
	mWidgetManager->RemoveWidget(mReplayDialog);
	RemoveSlotMachineDialog();

	if (mEndLevelDialog->mWidgetManager == NULL || mEndLevelDialog->mVisible != false) {
		mWidgetManager->RemoveWidget(mEndLevelDialog);
	}
	else {
		mEndLevelDialog->DoScrollOff(false);
	}

	SyncModeOptions();
	gSexyApp->mMusicInterface->StopMusic(0);
	if (!mLogicMgr->mUnk0xf5) {
		PlayMusic();
	}

	if (!mUnk0x1d4.empty()) {
		LoadLevel(mUnk0x1d4);
	}
	else {
		Clear(false);
		SetupLevel();
	}
}

// FUNCTION: POPCAPGAME1 0x0042db70
void Board::LoadEasterEggLevel(std::string& param_1, int param_2)
{
	if (mApp->mGameMode == QUICK_PLAY || mApp->mGameMode == DUEL) {
		std::string levelName = "levels/" + param_1;
		std::string levelPath = levelName + ".dat";
		mUnk0x1d4 = levelPath;
		mUnk0x123 = true;
		mUnk0x124 = param_2;
		Reset();
	}
}

// FUNCTION: POPCAPGAME1 0x0042dc60
void Board::ActivateTypingCheck(int param_1)
{
	std::string aString;
	int iVar5;
	bool bVar10;
	uint uVar6;
	bool bVar7;
	switch (param_1) {
	case 0:
		if ((mLogicMgr->mUnk0x4 != 1) || (mUnk0xb4 != 2)) {
			return;
		}

		iVar5 = mLogicMgr->mUnk0x128;
		bVar10 = mLogicMgr->mUnk0x1cc[iVar5] != POWERUP_2;
		uVar6 = (uint) bVar10;
		*(uint*) (mLogicMgr->mUnk0x1cc[iVar5]) = (int) (uVar6 << 0x1f) >> 0x1f & 2;
		*(uint*) (mLogicMgr->mUnk0x1e4[iVar5]) = (int) (uVar6 << 0x1f) >> 0x1f & 1000;
		mLogicMgr->ActivatePowerup(POWERUP_2, bVar10);
		break;

	case 1:
		if (mLogicMgr->mUnk0x4 != 1) {
			return;
		}

		mLogicMgr->SetWearHat(true);
		break;

	case 2:
		SetShowBackground(false);
		break;

	case 3:
		bVar7 = !mUnk0x11d;
		mUnk0x11d = bVar7;
		aString = bVar7 ? "Zoom Enabled" : "Zoom Disabled";
		break;

	case 4:
		bVar7 = !mUnk0x11e;
		mUnk0x11e = bVar7;
		aString = bVar7 ? "RightClick Speedup Enabled" : "RightClick Speedup Disabled";
		break;

	case 5:
		LoadEasterEggLevel(std::string("seattle"), 0);
		break;

	case 6:
		LoadEasterEggLevel(std::string("piano"), 1);
		break;

	case 7:
		LoadEasterEggLevel(std::string("pitcher"), 2);
		break;

	case 8:
		LoadEasterEggLevel(std::string("tennisracket"), 3);
		break;

	default:
		return;
	}
	if (!aString.empty()) {
		FloatingText* floatingText = mLogicMgr->AddStandardText(
			aString,
			mGun->mUnk0x114,
			mGun->mUnk0x118 + ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp54,2698", 0x5a),
			0x30
		);

		floatingText->mUnk0x68 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp55,2702", 100) + 10;
		floatingText->mUnk0x60 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp56,2704", 0xffff00);
		floatingText->mUnk0x54 = 0xffffffff;
		floatingText->mUnk0x8c = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp57,2706", 0.0f);
		floatingText->mUnk0x78 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp58,2707", 10);
		floatingText->mUnk0x74 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp59,2708", 10);
	}
}

// FUNCTION: POPCAPGAME1 0x00410940
void Board::DrawScreenSaver(Graphics* g)
{
	g->SetColor(Color(0));
	g->FillRect(0, 0, mWidth, mHeight);

	g->SetFont(FONT_OVERLOAD24OUTLINE);

	g->SetColor(Color(0xffffff00));

	std::string str = "Peggle ScreenSaver Will Resume in";
	Rect rect;
	rect.mWidth = mWidth;
	rect.mX = 0;
	rect.mY = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp64,2976", 200);
	rect.mHeight = 0;
	g->WriteWordWrapped(rect, str);

	str = StrFormat("%d", mUnk0x1c8 / 100 + 1);
	g->SetFont(FONT_OVERLOAD24OUTLINE);
	rect.mY += ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Board.cpp65,2981", 0x3c);
	g->WriteWordWrapped(rect, str);
}

// FUNCTION: POPCAPGAME1 0x004024e0
bool Board::EditingLevel()
{
	return mLevelEditor->mWidgetManager != NULL;
}
