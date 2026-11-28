#include "Poly.h"

#include "Board.h"
#include "DataSync.h"
#include "EffectMgr.h"
#include "Line.h"
#include "Mover.h"
#include "PhysObj.h"
#include "Res.h"
#include "SoundMgr.h"
#include "ThunderCommon.h"

#include <SexyAppFramework/SexyVector.h>
#include <SexyAppFramework/MemoryImage.h>
#include <algorithm>
#include <vector>

using namespace Sexy;

// FUNCTION: POPCAPGAME1 0x00481670
Poly::Poly()
{
	InitDefaults();
	mUnk0x118 = 0.0f;
	mUnk0x12d = true;
	mUnk0x114 = 0.0f;
	mUnk0x12e = true;
	mPhysType = PHYS_POLY;
	mUnk0x12c = false;
}

/*// STUB: POPCAPGAME1 0x00487c00
Poly::Poly()
{
}*/

// SYNTHETIC: POPCAPGAME1 0x00483300
// Sexy::Poly::`scalar deleting destructor'

// TEMPLATE: POPCAPGAME1 0x0047daa0
// std::_Destroy_range<Sexy::SmartPtr<Sexy::Line>,std::allocator<Sexy::SmartPtr<Sexy::Line> > >

// FUNCTION: POPCAPGAME1 0x00481770
Poly::~Poly()
{
}

// FUNCTION: POPCAPGAME1 0x00487270
bool Poly::EditGetSetValHook(const std::string& param_1, bool param_2)
{
	bool isMover = false;
	if (!EditKeyPrefix(param_1, "mover_") || mMover == NULL) {
		bool isMover = false;
	}
	else {
		bool isMover = true;
	}

	if (PhysObj::EditGetSetValHook(param_1, param_2)) {
		if (isMover && mMover != NULL) {
			mMover->mRotation = mUnk0x11c;
		}
		return true;
	}

	if (param_1 == "poly_convex") {
		EditValSyncBool(mUnk0x12d);
		return true;
	}
	else if (param_1 == "poly_imagetile") {
		EditValSyncBool(mUnk0x12f);
		return true;
	}
	else if (param_1 == "poly_imagemirror") {
		EditValSyncBool(mUnk0x130);
		return true;
	}
	else if (param_1 == "poly_growtype") {
		EditValSyncNum(mUnk0x13c);
		return true;
	}
	else if (param_1 == "poly_width" || param_1 == "poly_height") {
		if (mUnk0x12c) {
			if (mUnk0xe8.size() == 5) {
				SexyVector2& aPoint0 = mUnk0xe8[0];
				SexyVector2& aPoint2 = mUnk0xe8[2];
				float width = abs(aPoint0.x - aPoint2.x) + 1.0f;
				float height = abs(aPoint0.y - aPoint2.y) + 1.0f;
				if (param_1 == "poly_width") {
					EditValSyncNum(width, 1.0f, 100000.0f);
				}
				else {
					EditValSyncNum(height, 1.0f, 100000.0f);
				}

				if (param_2) {
					InitFromRect(mUnk0x114 + (width - 1.0f) * -0.5, mUnk0x118 + (height - 1.0f) * -0.5, width, height);
				}

				return true;
			}
		}
		else {
			return false;
		}
	}
	else if (param_1 == "poly_normaldir") {
		if (!param_2) {
			SetEditValNum(mUnk0x134);
			return true;
		}
		else {
			int aNormalDir = GetEditValNum();
			if (aNormalDir < -1) {
				SetNormalDir(aNormalDir | -1);
				return true;
			}
			else if (1 < aNormalDir) {
				SetNormalDir(aNormalDir);
				return true;
			}
		}
	}
	else if (param_1 == "poly_rotation") {
		if (!param_2) {
			SetEditValNum(mUnk0x11c * 180.0f / SEXY_PI);
			return true;
		}
		else {
			float aRotation = GetEditValNum();
			SetRotation(aRotation * SEXY_PI / 180.0f);
			return true;
		}
	}
	else if (param_1 == "poly_scale") {
		if (!param_2) {
			SetEditValNum(mUnk0x124);
			return true;
		}
		else {
			float aScale = GetEditValNum();
			SetScale(aScale);
			return true;
		}
	}

	return PhysObj::EditGetSetValHook(param_1, param_2);
}

// FUNCTION: POPCAPGAME1 0x00488010
void Poly::SyncState(DataSync& theSync)
{
	SyncCommon(theSync, true);
}

// FUNCTION: POPCAPGAME1 0x00481720
int Poly::GetClass()
{
	return 3;
}

// FUNCTION: POPCAPGAME1 0x00476e60
void PolyLineHelper(Graphics* g, SexyVector2 param_1, SexyVector2 param_2)
{
	SexyVector2 dir = (param_2 - param_1).Normalize();

	float off_x = dir.y * 3.0;
	float off_y = -dir.x * 3.0;

	int x1 = param_1.x - off_x;
	int y1 = param_1.y - off_y;
	int x2 = param_2.x - off_x;
	int y2 = param_2.y - off_y;

	g->DrawLine(x1, y1, x2, y2);
}

// FUNCTION: POPCAPGAME1 0x0047ea90
void Poly::EditDrawOutline(Graphics* g)
{
	EnsureLines();
	Rect aRect;
	if (GetStandardRect(&aRect)) {
		aRect.mX += -3;
		aRect.mY += -3;
		aRect.mWidth += 6;
		aRect.mHeight += 6;
		g->DrawRect(aRect);
	}
	else {
		for (int i = 0; i < mUnk0x108.size(); i++) {
			Line* aLine = mUnk0x108[i];
			SexyVector2 aPoint0 = SexyVector2(aLine->mUnk0xec, aLine->mUnk0xf4);
			SexyVector2 aPoint1 = SexyVector2(aLine->mUnk0xf0, aLine->mUnk0xf8);
			PolyLineHelper(g, aPoint0, aPoint1);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0047eb70
void Poly::EditDrawPoints(Graphics* g)
{
	EnsureLines();
	float centerX = (mRight + mLeft) * 0.5f;
	float centerY = (mBottom + mTop) * 0.5f;
	if ((mUnk0x114 < centerX - 10.0f || mUnk0x114 > centerX + 10.0f ||
		 mUnk0x118 < centerY - 10.0f || mUnk0x118 > centerY + 10.0f) &&
		!PointInside(mUnk0x114, mUnk0x118)) {
		int pointCount = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp103,1055", 5);
		for (int i = 0; i < pointCount; i++) {
			float amount = (i + 0.5f) / pointCount;
			float inverse = 1.0f - amount;
			g->FillRect(
				(int)(mUnk0x114 * inverse + centerX * amount),
				(int)(mUnk0x118 * inverse + centerY * amount),
				1,
				1);
		}
		g->FillRect((int)mUnk0x114, (int)mUnk0x118, 1, 1);
	}

	g->FillRect((int)(mUnk0x114 - 1.0f), (int)(mUnk0x118 - 1.0f), 3, 3);
	for (int i = 0; i < (int)mUnk0x108.size(); i++) {
		Line* line = mUnk0x108[i];
		g->FillRect((int)(line->mUnk0xec - 1.0f), (int)(line->mUnk0xf4 - 1.0f), 3, 3);
	}
}

// FUNCTION: POPCAPGAME1 0x0047edb0
bool Poly::EditContains(float param_1, float param_2, bool param_3)
{
	EnsureLines();
	int local_30 = param_3 ? 20 : 5;

	Rect aRect;
	if (mUnk0x134 == -1 && GetStandardRect(&aRect) && !param_3) {
		aRect.mY -= 5;
		aRect.mX -= 5;
		aRect.mWidth = 10;
		aRect.mHeight = 10;
		return aRect.Contains((int) param_1, (int) param_2);
	}

	int iVar1 = (int) (mUnk0x114 - 5.0f);
	int iVar2 = (int) (mUnk0x118 - 5.0f);
	int iVar4 = (int) param_2;
	int iVar3 = (int) param_1;
	if (iVar3 < iVar1 || iVar1 + 10 <= iVar3 || iVar4 < iVar2 || iVar2 + 10 <= iVar4) {
		if (param_1 < mLeft - local_30) {
			return false;
		}
		if (local_30 < mRight - param_1) {
			return false;
		}
		if (param_2 < mTop - local_30) {
			return false;
		}
		if (local_30 + mBottom < param_2) {
			return false;
		}

		for (int i = 0; i < (int) mUnk0x108.size(); i++) {
			if (mUnk0x108.size() <= i) {
				if (!mUnk0x12e) {
					return false;
				}

				return PointInside(param_1, param_2);
			}

			float distance = mUnk0x108[i]->GetDistanceFromPoint(param_1, param_2);
			if (distance <= local_30) {
				return true;
			}
		}
	}
}

// STUB: POPCAPGAME1 0x00484ed0
void Poly::EditGetDragMode(float param_1, float param_2)
{
}

// FUNCTION: POPCAPGAME1 0x00486fe0
void Poly::EditDoPointDrag(float param_1, float param_2)
{
	if (mUnk0xd8 == 0) {
		return;
	}
	if (mUnk0xd8 == -1) {
		MoveCenterTo(param_1, param_2);
		return;
	}

	FRect rect;
	if (!GetStandardRectF(&rect)) {
		if (mUnk0xd8 < 1 || mUnk0xd8 > (int)mUnk0xe8.size()) {
			return;
		}

		bool moveClosingPoint = false;
		if (mUnk0xd8 == 1) {
			moveClosingPoint = mUnk0xe8.front() == mUnk0xe8.back();
		}
		if (mUnk0x11c != 0.0f) {
			RotateXY(&param_1, &param_2, mUnk0x114, mUnk0x118, -mUnk0x11c);
		}

		SexyVector2& point = mUnk0xe8[mUnk0xd8 - 1];
		point.x = param_1 - mUnk0x114;
		point.y = param_2 - mUnk0x118;
		if (moveClosingPoint) {
			mUnk0xe8.back() = mUnk0xe8.front();
		}
		InitFromPoints();
		return;
	}

	float mLeft = rect.mX;
	float mTop = rect.mY;
	float mRight = rect.mX + rect.mWidth;
	float mBottom = rect.mY + rect.mHeight;
	switch (mUnk0xd8) {
	case 1:
		mLeft = param_1;
	case 2:
		mTop = param_2;
		break;
	case 3:
		mRight = param_1;
		mTop = param_2;
		break;
	case 4:
		mLeft = param_1;
		break;
	case 5:
		mRight = param_1;
		break;
	case 6:
		mLeft = param_1;
	case 7:
		mBottom = param_2;
		break;
	case 8:
		mRight = param_1;
		mBottom = param_2;
		break;
	default:
		return;
	}

	if (mRight < mLeft) {
		std::swap(mLeft, mRight);
	}
	if (mBottom < mTop) {
		std::swap(mTop, mBottom);
	}
	float height = max((mBottom - mTop) + 1.0f, 1.0f);
	float width = max((mRight - mLeft) + 1.0f, 1.0f);
	InitFromRect(mLeft, mTop, width, height);
}

// FUNCTION: POPCAPGAME1 0x0052a680
void Poly::EditFinishDrag()
{
}

// FUNCTION: POPCAPGAME1 0x00485540
void Poly::EditReflect(float param_1, float param_2, bool param_3, bool param_4)
{
	PhysObj::EditReflect(param_1, param_2, param_3, param_4);
	if (!param_4) {
		return;
	}

	for (int i = 0; i < (int)mUnk0xe8.size(); i++) {
		if (param_3) {
			mUnk0xe8[i].x = -mUnk0xe8[i].x;
		}
		else {
			mUnk0xe8[i].y = -mUnk0xe8[i].y;
		}
	}
	std::reverse(mUnk0xe8.begin(), mUnk0xe8.end());
	InitFromPoints();
}

// FUNCTION: POPCAPGAME1 0x00476d70
void Poly::SetPos(float param_1, float param_2)
{
	mUnk0x146 = true;
	float fVar1 = param_1 - mUnk0x114;
	float fVar2 = param_2 - mUnk0x118;
	mUnk0x114 = param_1;
	mUnk0x118 = param_2;
	mLeft += fVar1;
	mRight += fVar1;
	mTop += fVar2;
	mBottom += fVar2;
}

// FUNCTION: POPCAPGAME1 0x00476d30
void Poly::Translate(float param_1, float param_2)
{
	SetPos(param_1 + mUnk0x114, param_2 + mUnk0x118);
}

// FUNCTION: POPCAPGAME1 0x0047bcd0
void Poly::SetVelocity(float param_1, float param_2)
{
	for (std::vector<SmartPtr<Line>>::iterator it = mUnk0x108.begin(); it != mUnk0x108.end(); ++it) {
		(*it)->SetVelocity(param_1, param_2);
	}
}

// FUNCTION: POPCAPGAME1 0x0047bd50
void Poly::Update()
{
	PhysObj::Update();
	if (mMover != NULL) {
		if (mUnk0x11c == mMover->mUnk0x64) {
			mUnk0x120 = 0.0f;
		}
		else {
			mUnk0x120 = mMover->mUnk0x64 - mUnk0x11c;
			while (SEXY_PI < mUnk0x120) {
				mUnk0x120 -= 2 * SEXY_PI;
			}

			while (mUnk0x120 < -SEXY_PI) {
				mUnk0x120 += 2 * SEXY_PI;
			}

			mUnk0x128 = mMover->mUnk0x64;
			mUnk0x11c = mMover->mUnk0x64;
			DelayedInitRotatedFromPoints(mMover->mUnk0x64);
		}
	}

	if (!mUnk0x78.empty() && mUnk0x78 != "movetoggle" && mUnk0x50 == ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp101,952", 0x28)) {
		mUnk0x130 = !mUnk0x130;
		mUnk0xb8 = -mUnk0xb8;
		AddBubbles(SOUND_FLIP);
	}

	if (0 < mUnk0x138) {
		mUnk0x138--;
		if ((mUnk0x13c & 0x100) == 0) {
			if ((mUnk0x13c & 0x1000) == 0 && mUnk0x144 != 0) {
				mUnk0x140 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp102,973", 100);
			}
		}
		else {
			mUnk0x25 = mUnk0x138 != 0;
		}
	}

	if (0 < mUnk0x140) {
		mUnk0x140--;
	}
}

// FUNCTION: POPCAPGAME1 0x0047d8c0
void Poly::UpdateSlowMo(float param_1)
{
	if (mMover != NULL) {
		float fVar1 = mMover->mUnk0x64;
		PhysObj::UpdateSlowMo(param_1);
		float fVar2 = mMover->mUnk0x64;
		mMover->mUnk0x64 = fVar1;
		mUnk0x128 = fVar2;
		if (mUnk0x11c != fVar2) {
			InitRotatedFromPoints(fVar2);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0047a160
void Poly::DrawShadow(Graphics* g)
{
	if (mPegInfo != NULL && mUnk0xb4 != NULL && mOutlineMode != 2 && g->mIs3D) {
		g->SetColorizeImages(true);
		g->SetColor(Color(0, ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp97,856", 0xff)));
		DrawImage(g, mUnk0x114 - 3.0f, mUnk0x118 + 3.0f, mUnk0x128, true, mUnk0x130);
		g->SetColorizeImages(false);
	}
}

// FUNCTION: POPCAPGAME1 0x0047e7e0
void Poly::Draw(Graphics* g)
{
	if (mUnk0xb4 == NULL || mOutlineMode == 2) {
		DrawPoly(g, mUnk0x40, mUnk0x44);
		return;
	}

	Rect rect;
	if (!mUnk0x12f || !GetStandardRect(&rect)) {
		bool smooth = !mUnk0x27 && (g->mIs3D || mUnk0x2d);
		if (mUnk0x138 == 0 || mUnk0x13c == 0) {
			DrawImage(g, mUnk0x114, mUnk0x118, mUnk0x128, smooth, mUnk0x130);
			if (mUnk0x140 > 0 &&
				(mUnk0x140 / ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp99,907", 20)) % 2 == 0) {
				g->SetColor(Color(ModVal(
					0,
					"SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp100,909",
					0x808080)));
				g->SetColorizeImages(true);
				g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				DrawImage(g, mUnk0x114, mUnk0x118, mUnk0x128, smooth, mUnk0x130);
				g->SetColorizeImages(false);
				g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
			}
		}
		else {
			float percent = mUnk0x138 / ModVal(
				0,
				"SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp98,902",
				20.0f);
			DrawImage(g, mUnk0x114, mUnk0x118, mUnk0x128, smooth, mUnk0x13c, percent);
		}
	}
	else {
		for (int x = 0; x < rect.mWidth; x += mUnk0xb4->mWidth) {
			int width = min(mUnk0xb4->mWidth, rect.mWidth - x);
			for (int y = 0; y < rect.mHeight; y += mUnk0xb4->mHeight) {
				int height = min(mUnk0xb4->mHeight, rect.mHeight - y);
				Rect source(0, 0, width, height);
				g->DrawImage(mUnk0xb4, x + rect.mX, y + rect.mY, source);
			}
		}
	}

	if (mOutlineMode == 1) {
		DrawPoly(g, 0, 0xffffff);
	}
}

// FUNCTION: POPCAPGAME1 0x0047a230
void Poly::DrawLight(Graphics* g)
{
	PhysObj::DrawLight(g);
}

// FUNCTION: POPCAPGAME1 0x0047b9d0
void Poly::NotifyCollision(PhysObj* param_1)
{
	// STRING: POPCAPGAME1 0x005f11d4
	if (mUnk0x78 == "movetoggle" && !mUnk0x26 && mMover != NULL && 0 < mMover->mTime) {
		if (mUnk0x4c % mMover->mTime < 10) {
			if (mUnk0x130) {
				float fVar1 = mUnk0xb8;
				mUnk0x130 = false;
				mUnk0xb8 = fVar1 * -1.0f;
			}
			SetMovingPercent(0.5f, false);
			AddBubbles(SOUND_FLIP);
		}
		else {
			if (!mUnk0x130) {
				float fVar1 = mUnk0xb8;
				mUnk0x130 = true;
				mUnk0xb8 = fVar1 * -1.0f;
			}
			SetMovingPercent(0.0f, false);
			AddBubbles(SOUND_FLIP);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0052a680
void Poly::AddedToGame()
{
}

// FUNCTION: POPCAPGAME1 0x00481750
SexyVector2 Poly::GetCenter()
{
	return SexyVector2(mUnk0x114, mUnk0x118);
}

// FUNCTION: POPCAPGAME1 0x00481730
float Poly::GetXPos()
{
	return mUnk0x114;
}

// FUNCTION: POPCAPGAME1 0x00481740
float Poly::GetYPos()
{
	return mUnk0x118;
}

// FUNCTION: POPCAPGAME1 0x00476de0
void Poly::SetActiveWithGrowAnim(bool param_1)
{
	bool aBool = false;
	if (!mUnk0x25 || (mUnk0x138 != 0 && mUnk0x13c)) {
		aBool = false;
	}
	else {
		aBool = true;
	}

	SetActive(param_1);
	if (aBool != mUnk0x25) {
		if (!param_1) {
			mUnk0x13c |= 0x100;
			mUnk0x25 = true;
		}
		else {
			mUnk0x13c &= 0xfffffeff;
		}
		mUnk0x138 = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp95,791", 0x14);
	}
}

// FUNCTION: POPCAPGAME1 0x00476b90
void Poly::InitDefaults()
{
	mUnk0x11c = 0.0f;
	mUnk0x120 = 0.0f;
	mUnk0x134 = 1;
	mUnk0x128 = 0.0f;
	mUnk0x138 = 0;
	mUnk0x13c = 0;
	mUnk0x124 = 0.0f;
	mUnk0x140 = 0;
	mUnk0x12f = false;
	mUnk0x130 = false;
	mUnk0x144 = true;
	mUnk0x145 = false;
	mUnk0x146 = false;
}

// FUNCTION: POPCAPGAME1 0x00476bf0
void Poly::AddBubbles(int param_1)
{
	if (!mUnk0x30) {
		Board* aBoard = GetBoard();
		if (aBoard) {
			if (-1 < param_1) {
				aBoard->mSoundMgr->AddSound(param_1, 0.0, 0.0, 0.0, 0x1e, -1.0f);
			}

			int xPos = 0.0f;
			if (!mUnk0x130) {
				xPos = mLeft;
			}
			else {
				xPos = mRight;
			}
			int yPos = mUnk0x118;

			int aNumBubbles = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp92,207", 2) + Rand() % ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp93,207", 3);
			for (int i = 0; i < aNumBubbles; i++) {
				Effect* aBubble = aBoard->mEffectMgr->AddBubble(Rand() % 21 - 10 * xPos, Rand() % 21 - 10 * yPos);
				aBubble->mUnk0xc = -Rand() % ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp94,213", 0x14);
			}
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0047bb90
void Poly::ActualSetPos(float param_1, float param_2)
{
	float fVar3 = param_1 - mUnk0x114;
	mUnk0x146 = false;
	float fVar4 = param_2 - mUnk0x118;
	mUnk0x114 = param_1;
	mUnk0x118 = param_2;
	mLeft = mLeft + fVar3;
	mRight = mRight + fVar3;
	mTop = mTop + fVar4;
	mBottom = mBottom + fVar4;

	int i = 0;
	for (std::vector<SmartPtr<Line>>::iterator it = mUnk0x108.begin(); it != mUnk0x108.end(); ++it, i++) {
		Line* aLine = *it;
		SexyVector2& aLineStart = mUnk0xf8[i];
		aLine->SetPos(mUnk0x114 + aLineStart.x, mUnk0x118 + aLineStart.y);
	}
}

// FUNCTION: POPCAPGAME1 0x0047bab0
void Poly::CalcBoundingBox()
{
	mLeft = 1.0e12f;
	mTop = 1.0e12f;
	mRight = -1.0e12f;
	mBottom = -1.0e12f;

	for (std::vector<SmartPtr<Line>>::iterator it = mUnk0x108.begin(); it != mUnk0x108.end(); ++it)
	{
		Line* aLine = *it;
		if (aLine->mLeft < mLeft)
			mLeft = aLine->mLeft;
		if (mRight < aLine->mRight)
			mRight = aLine->mRight;
		if (aLine->mTop < mTop)
			mTop = aLine->mTop;
		if (mBottom < aLine->mBottom)
			mBottom = aLine->mBottom;
	}
}

// FUNCTION: POPCAPGAME1 0x0047d3a0
void Poly::CheckConvex()
{
	if (mUnk0xe8.size() <= 2)
		return;

	SexyVector2& aFirst = mUnk0xe8.front();
	SexyVector2& aLast = mUnk0xe8.back();
	mUnk0x12e = aFirst.x == aLast.x && aFirst.y == aLast.y;
	if (!mUnk0x12e)
	{
		mUnk0x12d = false;
		return;
	}

	mUnk0x12d = true;
	float aCrossSign = 0.0f;
	SexyVector2 aCurrent = aFirst;
	SexyVector2 aPrevious(
		aFirst.x - mUnk0xe8[mUnk0xe8.size() - 2].x,
		aFirst.y - mUnk0xe8[mUnk0xe8.size() - 2].y);

	for (int i = 1; i < (int) mUnk0xe8.size(); i++)
	{
		SexyVector2& aPoint = mUnk0xe8[i];
		SexyVector2 aDelta(aPoint.x - aCurrent.x, aPoint.y - aCurrent.y);
		float aCross = aDelta.y * aPrevious.x - aDelta.x * aPrevious.y;
		if ((aCrossSign < 0.0f && aCross > 0.0f) || (aCrossSign > 0.0f && aCross < 0.0f))
		{
			mUnk0x12d = false;
			return;
		}
		if (aCrossSign == 0.0f && aCross != 0.0f)
			aCrossSign = aCross;
		aCurrent = aPoint;
		aPrevious = aDelta;
	}
}

// FUNCTION: POPCAPGAME1 0x0047d5b0
void Poly::InitRotatedFromPoints(float param_1)
{
	if (1 < mUnk0xe8.size()) {
		mUnk0x145 = false;
		mUnk0x146 = false;
		float fVar1 = cos(param_1);
		float fVar2 = sin(param_1);

		SexyVector2& aPoint0 = mUnk0xe8[0];
		float fVar3 = fVar2 * aPoint0.y - fVar1 * aPoint0.x;
		float fVar4 = fVar1 * aPoint0.y + fVar2 * aPoint0.x;

		int aLineCount = static_cast<int>(mUnk0xe8.size()) - 1;

		for (int i = 0; i < aLineCount; ++i) {
			SexyVector2& aPoint = mUnk0xe8[i];
			float fVar5 = aPoint.x;
			float fVar6 = aPoint.y;
			float fVar7 = fVar1 * fVar5 + fVar2 * fVar6;
			float fVar8 = fVar6 * fVar1 - fVar2 * fVar5;

			Line* aLine = mUnk0x108[i];
			aLine->Init(
				fVar3 + mUnk0x114,
				mUnk0x118 + fVar4,
				fVar7 + mUnk0x114,
				mUnk0x118 + fVar8
			);

			SexyVector2& aLineStart = mUnk0xf8[i];
			aLineStart.x = aLine->mUnk0xec - mUnk0x114;
			aLineStart.y = aLine->mUnk0xf4 - mUnk0x118;
		}

		CalcBoundingBox();
	}
}

// FUNCTION: POPCAPGAME1 0x0047a010
void Poly::DelayedInitRotatedFromPoints(float param_1)
{
	mTop = 1000000000000;
	mLeft = 1000000000000;
	mBottom = -1000000000000;
	mRight = -1000000000000;

	float fVar1 = cos(param_1);
	float fVar2 = sin(param_1);

	for (int i = 0; i < mUnk0xe8.size(); i++) {
		float x = mUnk0xe8[i].x;
		float y = mUnk0xe8[i].y;
		float fVar3 = fVar2 * y + fVar1 * x + mUnk0x114;
		float fVar4 = (y * fVar1 - fVar2 * x) + mUnk0x118;

		if (fVar3 < mLeft) {
			mLeft = fVar3;
		}
		if (mRight < fVar3 && fVar3 != mRight) {
			mRight = fVar3;
		}
		if (fVar4 < mTop) {
			mTop = fVar4;
		}
		if (mBottom <= fVar4 && fVar4 != mBottom) {
			mBottom = fVar4;
		}
	}

	mUnk0x145 = true;
}

// FUNCTION: POPCAPGAME1 0x0047d880
void Poly::EnsureLines()
{
	if (mUnk0x145) {
		InitRotatedFromPoints(mUnk0x11c);
	}
	else if (mUnk0x146) {
		ActualSetPos(mUnk0x114, mUnk0x118);
	}
}

// FUNCTION: POPCAPGAME1 0x0047d930
bool Poly::PointInside(float param_1, float param_2)
{
	EnsureLines();
	uint uVar1 = 0;
	for (int i = 0; i < mUnk0x108.size(); i++) {
		Line* aLine = mUnk0x108[i];
		float fVar1 = aLine->mUnk0xf4;
		float fVar2 = aLine->mUnk0xf8;
		if ((fVar1 != fVar2 && fVar1 <= param_2 && param_2 < fVar2) ||
			(fVar2 <= param_2 && param_2 < fVar1) && (fVar1 == fVar2) || (fVar1 < param_1) && (param_1 < ((param_2 - fVar1) * aLine->mUnk0xf0 - aLine->mUnk0xec)) / (fVar2 - fVar1) + aLine->mUnk0xec) {
			uVar1++;
		}
	}
	return uVar1 & 1;
}

// FUNCTION: POPCAPGAME1 0x0047e4b0
bool Poly::GetStandardRectF(FRect* param_1)
{
	if (!mUnk0x12c || mUnk0x108.size() != 4 || mUnk0x11c != 0.0f)
		return false;

	EnsureLines();
	Line* aStartLine = mUnk0x108.front();
	Line* anOppositeLine = mUnk0x108[mUnk0x108.size() - 2];
	param_1->mX = aStartLine->mUnk0xec;
	param_1->mY = aStartLine->mUnk0xf4;
	param_1->mWidth = anOppositeLine->mUnk0xec - aStartLine->mUnk0xec;
	param_1->mHeight = anOppositeLine->mUnk0xf4 - aStartLine->mUnk0xf4;
	return true;
}

// FUNCTION: POPCAPGAME1 0x0047e390
bool Poly::GetStandardRect(Rect* param_1)
{
	if (!mUnk0x12c || mUnk0x108.size() != 4 || mUnk0x11c != 0.0f)
		return false;

	EnsureLines();
	Line* aStartLine = mUnk0x108.front();
	Line* anOppositeLine = mUnk0x108[mUnk0x108.size() - 2];
	param_1->mX = (int) aStartLine->mUnk0xec;
	param_1->mY = (int) aStartLine->mUnk0xf4;
	param_1->mWidth = (int) (anOppositeLine->mUnk0xec - aStartLine->mUnk0xec);
	param_1->mHeight = (int) (anOppositeLine->mUnk0xf4 - aStartLine->mUnk0xf4);
	return true;
}

// FUNCTION: POPCAPGAME1 0x0047ef90
bool Poly::EditIntersects(Rect* param_1)
{
	EnsureLines();

	Rect aStandardRect;
	if (mUnk0x134 == -1 && GetStandardRect(&aStandardRect))
	{
		Rect aHandleRect(aStandardRect.mX - 5, aStandardRect.mY - 5, 10, 10);
		return aHandleRect.Intersects(*param_1);
	}

	Rect aBounds(
		(int) mLeft,
		(int) mTop,
		(int) (mRight - mLeft),
		(int) (mBottom - mTop));
	if (!aBounds.Intersects(*param_1))
		return false;

	for (int i = 0; i < (int) mUnk0x108.size(); i++)
	{
		if (mUnk0x108[i]->IsPartlyInsideRect(param_1))
			return true;
	}
	return false;
}

// FUNCTION: POPCAPGAME1 0x0047e5b0
void Poly::DrawPoly(Graphics* g, int param_2, int param_3)
{
	if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Poly.cpp96,809", true)) {
		EnsureLines();
	}

	if (param_2 != 0) {
		g->SetColor(Color(param_2));
		Rect rect;
		if (GetStandardRect(&rect)) {
			g->FillRect(rect);
		}
		else if (mUnk0x108.size() >= 2) {
			Point points[100];
			int pointCount = min((int)mUnk0x108.size(), 100);
			for (int i = 0; i < (int)mUnk0x108.size(); i++) {
				Line* line = mUnk0x108[i];
				points[i].mX = (int)line->mUnk0xec;
				points[i].mY = (int)line->mUnk0xf4;
			}
			g->PolyFill(points, pointCount, mUnk0x12d);
		}
	}

	if (param_3 != 0) {
		g->SetColor(Color(param_3));
		for (int i = 0; i < (int)mUnk0x108.size(); i++) {
			Line* line = mUnk0x108[i];
			g->DrawLine(
				(int)line->mUnk0xec,
				(int)line->mUnk0xf4,
				(int)line->mUnk0xf0,
				(int)line->mUnk0xf8);
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0047dfe0
bool Poly::CheckCollision(
	SexyVector2* param_1,
	SexyVector2* param_2,
	float param_3,
	float* param_4,
	SexyVector2* param_5,
	SexyVector2* param_6,
	SexyVector2* param_7,
	SexyVector2* param_8
)
{
	if (mLeft - 20.0f > param_1->x + param_3 ||
		param_1->x - param_3 > mRight + 20.0f ||
		mTop - 20.0f > param_1->y + param_3 ||
		param_1->y - param_3 > mBottom + 20.0f)
	{
		return false;
	}

	EnsureLines();
	bool isConvex = mUnk0x12d;
	bool checkPenetration = mUnk0x134 == 1 && mUnk0x12e;
	float aClosestDepth = 1.0e7f;
	Line* aClosestLine = NULL;
	Line* aHitLine = NULL;
	uint aCrossingCount = 0;

	for (std::vector<SmartPtr<Line>>::iterator it = mUnk0x108.begin();
		it != mUnk0x108.end(); ++it)
	{
		Line* aLine = it->get();
		if (aLine->CheckCollision(
			param_1, param_2, param_3, param_4,
			param_5, param_6, param_7, false))
		{
			aHitLine = aLine;
		}

		if (checkPenetration)
		{
			SexyVector2 aDelta = *param_1 - SexyVector2(aLine->mUnk0xec, aLine->mUnk0xf4);
			float aDepth = -SexyVector2(aLine->mUnk0x104, aLine->mUnk0x108).Dot(aDelta);
			bool isCandidate = isConvex;
			if (!isConvex)
			{
				float aStartY = aLine->mUnk0xf4;
				float anEndY = aLine->mUnk0xf8;
				if ((aStartY != anEndY && aStartY <= param_1->y && param_1->y < anEndY) ||
					(anEndY <= param_1->y && param_1->y < aStartY))
				{
					float anIntersectX =
						((param_1->y - aStartY) * (aLine->mUnk0xf0 - aLine->mUnk0xec)) /
						(anEndY - aStartY) + aLine->mUnk0xec;
					if (param_1->x < anIntersectX)
						aCrossingCount++;
				}
				isCandidate = aDepth > 0.0f;
			}

			if (isCandidate && aDepth < aClosestDepth)
			{
				aClosestDepth = aDepth;
				aClosestLine = aLine;
			}
		}
	}

	if (isConvex && aClosestDepth > 0.0f)
		aCrossingCount = 1;

	if ((aCrossingCount & 1) != 0 && aClosestLine != NULL && *param_4 != 0.0f)
	{
		*param_4 = 0.0f;
		SexyVector2 aNormal(aClosestLine->mUnk0x104, aClosestLine->mUnk0x108);
		*param_5 = *param_1 + aNormal * (aClosestDepth + param_3);
		aClosestLine->CalcEdgeHitVelocity(&aNormal, param_7);
		*param_6 = aNormal;
		aHitLine = aClosestLine;
	}

	if (aHitLine != NULL)
	{
		if (mUnk0x120 != 0.0f)
		{
			param_8->x += (param_5->y - mUnk0x118) * mUnk0x120;
			param_8->y -= mUnk0x120 * (param_5->x - mUnk0x114);
		}
		return true;
	}
	return false;
}

// FUNCTION: POPCAPGAME1 0x0047d810
void Poly::SetRotation(float param_1)
{
	if (param_1 == mUnk0x11c)
		return;

	mUnk0x128 = mUnk0x11c = NormalizeAngle(param_1);
	if (mMover.get() != NULL)
		mMover->mRotation = mUnk0x11c;
	InitRotatedFromPoints(mUnk0x11c);
}

// FUNCTION: POPCAPGAME1 0x00483330
void Poly::AddPoint(float param_1, float param_2)
{
	mUnk0xe8.push_back(SexyVector2(param_1, param_2));
}

// FUNCTION: POPCAPGAME1 0x00484730
void Poly::InitFromPoints()
{
	int aLineCount = (int) mUnk0xe8.size() - 1;
	if ((int) mUnk0x108.size() != aLineCount)
	{
		mUnk0x108.clear();
		for (int i = 0; i < aLineCount; i++)
		{
			mUnk0x108.push_back(new Line(0.0f, 0.0f, 0.0f, 0.0f));
			mUnk0x108.back()->mUnk0x111 = mUnk0x134 != 0;
			mUnk0xf8.push_back(SexyVector2(0.0f, 0.0f));
		}
	}

	if (mUnk0x11c == 0.0f)
	{
		for (int i = 0; i < aLineCount; i++)
		{
			SexyVector2& aStart = mUnk0xe8[i];
			SexyVector2& anEnd = mUnk0xe8[i + 1];
			Line* aLine = mUnk0x108[i];
			aLine->Init(
				aStart.x + mUnk0x114,
				aStart.y + mUnk0x118,
				anEnd.x + mUnk0x114,
				anEnd.y + mUnk0x118);
			mUnk0xf8[i] = SexyVector2(aLine->mUnk0xec - mUnk0x114, aLine->mUnk0xf4 - mUnk0x118);
		}
		CalcBoundingBox();
	}
	else
	{
		InitRotatedFromPoints(mUnk0x11c);
	}

	CheckConvex();
}

// TEMPLATE: POPCAPGAME1 0x0047b080
// std::_Reverse<Sexy::SexyVector2 *>

// FUNCTION: POPCAPGAME1 0x00484e80
void Poly::ReverseLines()
{
	std::reverse(mUnk0xe8.begin(), mUnk0xe8.end());
	InitFromPoints();
}

// FUNCTION: POPCAPGAME1 0x00486e20
void Poly::SetNormalDir(int param_1)
{
	if (param_1 == -mUnk0x134)
	{
		ReverseLines();
	}
	else if (param_1 == 0)
	{
		for (std::vector<SmartPtr<Line>>::iterator it = mUnk0x108.begin(); it != mUnk0x108.end(); ++it)
			(*it)->mUnk0x111 = false;
		mUnk0x134 = 0;
		return;
	}
	mUnk0x134 = param_1;
}

// FUNCTION: POPCAPGAME1 0x00484dc0
void Poly::Close()
{
	if (mUnk0xe8.size() > 1)
	{
		SexyVector2& aFirst = mUnk0xe8.front();
		SexyVector2& aLast = mUnk0xe8.back();
		float aDx = aLast.x - aFirst.x;
		float aDy = aLast.y - aFirst.y;
		if (aDx * aDx + aDy * aDy < 100.0f)
			aLast = aFirst;
		else
			mUnk0xe8.push_back(aFirst);
		InitFromPoints();
	}
}

// FUNCTION: POPCAPGAME1 0x00484b30
void Poly::MoveCenterTo(float param_1, float param_2)
{
	float fVar1 = param_1 - mUnk0x114;
	float fVar2 = param_2 - mUnk0x118;
	for (int i = 0; i < (int)mUnk0xe8.size(); i++) {
		SexyVector2& aPoint = mUnk0xe8[i];
		aPoint.x -= fVar1;
		aPoint.y -= fVar2;
	}

	mUnk0x114 += fVar1;
	mUnk0x118 += fVar2;
	mUnk0xb8 -= fVar1;
	mUnk0xbc -= fVar2;

	if (mMover != NULL) {
		mMover->Translate(fVar1, fVar2);
		InitFromPoints();
	} else {
		InitFromPoints();
	}
}

// FUNCTION: POPCAPGAME1 0x00484a80
void Poly::SetScale(float param_1)
{
	if (param_1 > 0) {
		float aScale = param_1 / mUnk0x124;
		for (int i = 0; i < (int)mUnk0xe8.size(); i++) {
			SexyVector2& aPoint = mUnk0xe8[i];
			aPoint.x *= aScale;
			aPoint.y *= aScale;
		}

		mUnk0x124 = param_1;
		InitFromPoints();
	}
}

// FUNCTION: POPCAPGAME1 0x00486d00
void Poly::InitFromRect(float param_1, float param_2, float param_3, float param_4)
{
	mUnk0xe8.clear();
	float fVar2 = (param_4 - 1.0) * 0.5;
	float fVar3 = (param_3 - 1.0) * 0.5;
	float fVar4 = -fVar3;
	float fVar5 = -fVar2;
	AddPoint(fVar5, fVar4);
	AddPoint(fVar5, fVar3);
	AddPoint(fVar2, fVar3);
	AddPoint(fVar2, fVar4);
	AddPoint(fVar5, fVar4);
	mUnk0x12c = true;
	mUnk0x114 = fVar2 + param_1;
	mUnk0x118 = fVar3 + param_2;
	InitFromPoints();
}

// TEMPLATE: POPCAPGAME1 0x004833a0
// Sexy::DataSync_SyncSTLVectorImplSimple<std::vector<Sexy::SexyVector2,std::allocator<Sexy::SexyVector2> >,Sexy::DataSyncFunc_SyncSexyVector2>

// TEMPLATE: POPCAPGAME1 0x00481950
// Sexy::DataSync_SyncSTLVectorImpl<std::vector<Sexy::SexyVector2,std::allocator<Sexy::SexyVector2> >,Sexy::DataSyncFunc_SyncSexyVector2,Sexy::DataSyncFunc_AllocStack<Sexy::SexyVector2> >

// FUNCTION: POPCAPGAME1 0x00487d00
void Poly::SyncCommon(DataSync& theSync, bool param_2)
{
	PhysObj::SyncState(theSync);
	if (theSync.mReader != NULL) {
		InitDefaults();
	}

	bool bVar3 = mMover != NULL;
	bool local_24 = mUnk0x134 != 1;
	bool local_1e = (mUnk0x11c == 0.0f || bVar3) ? false : true;
	bool local_1f = mUnk0x120 != 1;
	bool local_21 = (mUnk0x124 == 1.0f || PhysObj::mSyncType != 1) ? false : true;
	bool local_22 = mUnk0x138 != 0;
	bool local_23 = mUnk0x13c != 0;
	bool local_25 = mUnk0x140 != 0;

	theSync.SyncBoolBit(mUnk0x12c);
	theSync.SyncBoolBit(local_24);
	theSync.SyncBoolBit(local_1e);
	theSync.SyncBoolBit(local_1f);
	theSync.SyncBoolBit(bVar3);
	theSync.SyncBoolBit(local_21);
	theSync.SyncBoolBit(mUnk0x12f);
	theSync.SyncBoolBit(mUnk0x130);
	theSync.EndBit();

	if (34 < theSync.mVersion) {
		theSync.SyncBoolBit(local_22);
		theSync.SyncBoolBit(local_23);
		theSync.SyncBoolBit(local_25);
		theSync.SyncBoolBit(mUnk0x144);
		theSync.EndBit();
	}

	if (local_1e) {
		theSync.SyncFloat(mUnk0x11c);
	}

	if (local_1f) {
		theSync.SyncFloat(mUnk0x120);
	}

	if (local_21) {
		theSync.SyncFloat(mUnk0x124);
	}
	
	if (local_24) {
		theSync.SyncSByte(mUnk0x134);
	}

	if (bVar3) {
		theSync.SyncFloat(mUnk0x114);
		theSync.SyncFloat(mUnk0x118);
	}

	if (theSync.mReader != NULL && !bVar3) {
		mUnk0x11c = mMover->mUnk0x64;
		mUnk0x114 = mMover->mUnk0x54;
		mUnk0x118 = mMover->mUnk0x58;
	}

	if (theSync.mReader != NULL) {
		mUnk0x128 = mUnk0x11c;
	}

	if (param_2) {
		DataSync_SyncSTLVectorImplSimple(theSync, mUnk0xe8, DataSyncFunc_SyncSexyVector2());
		if (PhysObj::mSyncType == 3) {
			if (theSync.mWriter != NULL) {
				EnsureLines();
			}
			theSync.SyncFloat(mLeft);
			theSync.SyncFloat(mRight);
			theSync.SyncFloat(mTop);
			theSync.SyncFloat(mBottom);
			DataSync_SyncSTLVectorImplSimple(theSync, mUnk0xf8, DataSyncFunc_SyncSexyVector2());
			DataSync_SyncSTLVectorImplSimple(theSync, mUnk0x108, DataSyncFunc_SyncClassPtr<Line>());
		} else if (theSync.mReader != NULL) {
			InitFromPoints();
		}
	}

	if (local_22) {
		theSync.SyncByte(mUnk0x138);
	}

	if (local_23) {
		theSync.SyncLong(mUnk0x13c);
	}

	if (local_25) {
		theSync.SyncLong(mUnk0x140);
	}
}
