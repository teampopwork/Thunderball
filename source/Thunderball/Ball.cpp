#include "Ball.h"
#include "DataSync.h"
#include "ThunderCommon.h"
#include "Board.h"
#include "SoundMgr.h"
#include "ThunderballApp.h"
#include "Res.h"
#include "PegInfo.h"
#include "Poly.h"
#include "BlendedImage.h"
#include "Mover.h"

#include <SexyAppFramework/SexyVector.h>
#include <SexyAppFramework/SoundManager.h>
#include <SexyAppFramework/SoundInstance.h>

using namespace Sexy;

// GLOBAL: POPCAPGAME1 0x00649d78
float Sexy::Ball::mDefRadius = 6.0f;

// FUNCTION: POPCAPGAME1 0x00480de0
Ball::Ball(bool param_1)
{
    mUnk0xe8 = mCurSortId;
    mUnk0x140 = param_1;
    mUnk0xe4 = 0;
    mPhysType = (param_1 != 0 ? PHYS_3 : PHYS_BALL);
    mRadius = mDefRadius;
    mUnk0x14c = 0;
    mUnk0x150 = 0;
    mUnk0xf8 = 0;
    mUnk0x154 = 0;
    mUnk0xf4 = 0;
    mUnk0x158 = -1000;
    mUnk0x174 = 0;
    mUnk0x148 = 1000000;
    mUnk0x170 = 0;
    mUnk0x160 = false;
    mUnk0x163 = true;
    mIsFireball = false;
    mUnk0x164 = false;
    mUnk0x165 = false;
    mUnk0x142 = false;
    mUnk0x143 = false;
    mUnk0x144 = false;
    mUnk0x145 = false;
    mUnk0x146 = false;
    mUnk0x18c = false;
    mUnk0x18d = false;
    mUnk0x162 = false;
    mUnk0x178 = 0;
    mUnk0x17c = 0;
    mUnk0x180 = 10000;
    mUnk0x184 = 0;
    SetPos(0.0f, 0.0f);
    SetVelocity(0.0f, 0.0f);
}

// SYNTHETIC: POPCAPGAME1 0x0047f130
// Sexy::Ball::`scalar deleting destructor'

// FUNCTION: POPCAPGAME1 0x0047dae0
Ball::~Ball()
{
    StopFireballSound();
}

// FUNCTION: POPCAPGAME1 0x00480400
bool Ball::EditGetSetValHook(std::string& param_1, bool param_2)
{
	if (mPhysType == PHYS_BALL) 
    {
        if (EditKeyPrefix(param_1, "mover_")) 
        {
            return false; 
        }
    }

    if (!PhysObj::EditGetSetValHook(param_1, param_2)) 
    {
        return false; 
    }
    {
        if (param_1 == "radius") 
        {
            EditValSyncNum(mRadius, 2.0, 200.0);
            
            if (param_2) 
            {
                SyncBounds();
                return true;
            }
        }
        return true;
    }

    return true;
}

// FUNCTION: POPCAPGAME1 0x00483410
void Ball::SyncState(DataSync& theSync)
{
    PhysObj::SyncState(theSync);
    if (theSync.mReader != NULL) {
        mUnk0x148 = 1000000;
        mUnk0x160 = 0;
        mUnk0x14c = 0;
        mUnk0x150 = 0;
        mUnk0x158 = -1000;
        mUnk0x154 = 0;
        mUnk0x15c = NULL;
        mUnk0x142 = false;
        mUnk0x170 = 0.0f;
        mUnk0x143 = false;
    }

    bool local_10 = mMover == NULL;
    bool local_11 = mUnk0x148 < 1000000;
    bool local_12 = mUnk0x14c != 0;
    bool local_13 = mUnk0x15c != NULL;
    bool local_14 = mUnk0x150 != 0;
    bool local_15 = mUnk0x158 != -1000;
    bool local_16 = mUnk0x154 != 0;

    theSync.SyncBoolBit(mUnk0x140);
    theSync.SyncBoolBit(local_10);
    theSync.SyncBoolBit(local_11);
    theSync.SyncBoolBit(mUnk0x160);
    theSync.SyncBoolBit(mUnk0x163);
    theSync.SyncBoolBit(local_12);
    theSync.SyncBoolBit(local_13);
    theSync.SyncBoolBit(mIsFireball);
    theSync.EndBit();

    if (!local_10) {
        if (mMover == NULL && theSync.mReader != NULL) {
            throw DataReaderException("");
        }
        mCenterX = mMover->mUnk0x54;
        mCenterY = mMover->mUnk0x58;
    } else {
        theSync.SyncFloat(mCenterX);
        theSync.SyncFloat(mCenterY);
    }
    theSync.SyncFloat(mRadius);
    if (mPhysType == PHYS_BALL) {
        theSync.SyncFloat(mUnk0xf4);
        theSync.SyncFloat(mUnk0xf8);
        theSync.SyncFloat(mVelocityX);
        theSync.SyncFloat(mVelocityY);
        theSync.SyncFloat(mUnk0x134);
        theSync.SyncFloat(mUnk0x138);
        theSync.SyncLong(mUnk0xe4);
        theSync.SyncFloat(mUnk0x10c[0].x);
        theSync.SyncFloat(mUnk0x10c[0].y);
        if (0xc <= theSync.mVersion) {
            for (int i = 0; i < 4; i++) {
                theSync.SyncFloat(mUnk0x10c[i].x);
                theSync.SyncFloat(mUnk0x10c[i].y);
            }
        }
        if (0xd <= theSync.mVersion) {
            theSync.SyncBoolBit(mUnk0x164);
            theSync.SyncBoolBit(mUnk0x165);
            theSync.SyncBoolBit(local_14);
            theSync.SyncBoolBit(local_15);
            theSync.SyncBoolBit(local_16);
            theSync.SyncBoolBit(mUnk0x142);
            theSync.SyncBoolBit(mUnk0x144);
            theSync.SyncBoolBit(mUnk0x145);
            theSync.EndBit();
        }

        if (0x18 <= theSync.mVersion) {
            theSync.SyncLong(mUnk0xe8);
        }
        bool local_17 = mUnk0x178 != 0;
        if (0x1e <= theSync.mVersion) {
            theSync.SyncBoolBit(mUnk0x146);
            theSync.SyncBoolBit(mUnk0x18d);
            theSync.SyncBoolBit(mUnk0x18c);
            theSync.SyncBoolBit(local_17);
            theSync.SyncBoolBit(mUnk0x162);
            theSync.EndBit();
        }

        if (local_11) {
            theSync.SyncLong(mUnk0x148);
        }

        if (local_12) {
            theSync.SyncLong(mUnk0x14c);
        }

        if (local_13) {
            DataSync_SyncSmartPtrFactory<PhysObj>(theSync, mUnk0x15c, NULL);
        }

        if (local_14) {
            theSync.SyncLong(mUnk0x150);
        }

        if (local_15) {
            theSync.SyncLong(mUnk0x158);
        }

        if (local_16) {
            theSync.SyncLong(mUnk0x154);
        }

        if (local_17) {
            theSync.SyncLong(mUnk0x178);
            theSync.SyncLong(mUnk0x17c);
            if (0x3e < theSync.mVersion) {
                theSync.SyncLong(mUnk0x180);
            }
        }

        if (mUnk0x18d) {
            DataSync_SyncSmartPtr<Ball>(theSync, mUnk0x188);
        }
    }

    if (theSync.mReader != NULL) {
        bool bVar1 = mIsFireball;
        mLeft = mCenterX - mRadius;
        mRight = mRadius + mCenterX;
        mTop = mCenterY - mRadius;
        mBottom = mCenterY + mRadius;
        mUnk0x104 = mCenterX;
        mUnk0x108 = mCenterY;
        if (bVar1) {
            StartFireballSound();
        }
    }
}

// FUNCTION: POPCAPGAME1 0x004547a0
int Ball::GetClass()
{
	return 7;
}

// FUNCTION: POPCAPGAME1 0x00474e60
void Ball::SetPos(float theX, float theY)
{
    mCenterX = theX;
    mCenterY = theY;
    mLeft = theX - mRadius;
    mRight = mRadius + theX;
    mTop = theY - mRadius;
    mBottom = mRadius + theY;
}

// FUNCTION: POPCAPGAME1 0x00474eb0
void Ball::Translate(float theDx, float theDy)
{
    mCenterX += theDx;
    mCenterY += theDy;
    mLeft += theDx;
    mRight += theDx;
    mTop += theDy;
    mBottom += theDy;
}

// FUNCTION: POPCAPGAME1 0x00475600
void Ball::SetVelocity(float theVx, float theVy)
{
    mVelocityX = theVx;
    mVelocityY = theVy;
}

// FUNCTION: POPCAPGAME1 0x0047a450
void Ball::Update()
{
	if (mUnk0x18c)
	{
		mUnk0x4c++;
		return;
	}

	if (mUnk0x140)
	{
		mUnk0xf4 = mCenterX;
		mUnk0xf8 = mCenterY;
		PhysObj::Update();
		mUnk0x141 = true;
		return;
	}

	PhysObj::Update();
	mUnk0x148++;
	if (mUnk0x150 != 0 && --mUnk0x150 == 0)
		mUnk0x154 = 0;

	mUnk0xe4++;
	if (mUnk0xe4 % 10 == 0)
	{
		int aHistoryCount = mUnk0xe4 / 10;
		if (aHistoryCount < 1)
			aHistoryCount = 1;
		else if (aHistoryCount > 6)
			aHistoryCount = 6;

		SexyVector2* aHistory = mUnk0x10c;
		aHistory[aHistoryCount - 1].x = mCenterX;
		aHistory[aHistoryCount - 1].y = mCenterY;
		bool aWasSlow = mUnk0x164;
		mUnk0x164 = false;
		for (int i = 0; i < aHistoryCount - 1; i++)
		{
			float aDx = aHistory[i].x - mCenterX;
			float aDy = aHistory[i].y - mCenterY;
			float aDistanceSquared = aDx * aDx + aDy * aDy;
			if (aDistanceSquared >= 4.0f)
			{
				mUnk0xe4 = 0;
				break;
			}
			if (aDistanceSquared >= 0.040000003f && !aWasSlow)
			{
				mUnk0xe4 -= 5;
				aWasSlow = true;
				mUnk0x164 = true;
			}
		}
	}

	mUnk0xf4 = mCenterX;
	mUnk0xf8 = mCenterY;
	if (mUnk0x14c > 0)
	{
		mUnk0xe4 = 0;
		if (--mUnk0x14c != 0)
		{
			mUnk0x141 = true;
			return;
		}

		SetActive(true);
		if (mUnk0x15c != NULL)
		{
			SetAbsPos(mUnk0x15c->GetXPos(), mUnk0x15c->GetYPos());
			mUnk0x15c = NULL;
		}
	}

	mVelocityY += PhysObj::mGravity;
	if (mUnk0x18d)
	{
		float aMaxHatY = mCenterY + 2.0;
		if (aMaxHatY < mUnk0x108)
			mUnk0x108 = aMaxHatY;

		mUnk0x104 += (mCenterX - mUnk0x104) * 0.25;
		mUnk0x108 += (mCenterY - mUnk0x108) * 0.25;
		if (mUnk0x188 != NULL)
		{
			float aHatX = mUnk0x104 + ModVal(
				0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp4,1048", 0);
			float aHatY = mUnk0x108 - ModVal(
				0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp5,1049", 21);
			mUnk0x188->SetPos(aHatX, aHatY);
		}
	}

	float aMaxSpeed = ModVal(
		0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp6,1055", 15.0f);
	SexyVector2 aVelocity(mVelocityX, mVelocityY);
	if (aVelocity.MagnitudeSquared() > aMaxSpeed * aMaxSpeed)
	{
		aVelocity = aVelocity.Normalize() * aMaxSpeed;
		mVelocityX = aVelocity.x;
		mVelocityY = aVelocity.y;
	}

	mLeft = mCenterX - mRadius + (mVelocityX < 0.0f ? mVelocityX : 0.0f);
	mRight = mCenterX + mRadius + (mVelocityX > 0.0f ? mVelocityX : 0.0f);
	mTop = mCenterY - mRadius + (mVelocityY < 0.0f ? mVelocityY : 0.0f);
	mBottom = mCenterY + mRadius + (mVelocityY > 0.0f ? mVelocityY : 0.0f);
	mUnk0x141 = false;
	mUnk0x142 = false;
	mUnk0x134 = mCenterX;
	mUnk0x138 = mCenterY;
}

// FUNCTION: POPCAPGAME1 0x0047a8d0
void Ball::UpdateSlowMo(float param_1)
{
    PhysObj::UpdateSlowMo(param_1);
    if (!mUnk0x140) {
        mUnk0x134 = mUnk0xf4 * (1.0f - param_1) + mCenterX * param_1;
        mUnk0x138 = mUnk0xf8 * (1.0f - param_1) + mCenterY * param_1;
    }
}

// FUNCTION: POPCAPGAME1 0x0047b0c0
void Ball::Draw(Graphics* g)
{
    if (mPhysType != PHYS_3) {
        if (!mUnk0x18c) {
            float local_c;
            float local_8;
        
            if (!mUnk0x140) {
                local_c = mUnk0x134;
                local_8 = mUnk0x138;
            }
            else {
                local_c = mCenterX;
                local_8 = mCenterY;
            }

            if (mRadius == 6.0f) {
                if (mUnk0x18d) {
                    DrawHat(g);
                }

                local_c -= mRadius;
                local_8 -= mRadius;
                g->SetColorizeImages(true);
                g->SetColor(Color(0x60000000));
                g->DrawImageF(IMAGE_BALLSHADOW, local_c - 2.0f, local_8 - 2.0f);
                g->SetColorizeImages(false);
                g->DrawImageF(IMAGE_BALL, local_c, local_8);
                return;
            }

            if (mIsFireball) {
                if (mUnk0x18d) {
                    DrawHat(g);
                }

                local_c -= mRadius;
                local_8 -= mRadius;
                Board* aBoard = GetBoard();
                float fVar3 = 0.0;
                if (aBoard != NULL) {
                    fVar3 = aBoard->mUnk0x1c4 + ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp11,1241", 0.05f);
                }

                g->DrawImageRotatedF(IMAGE_FIREBALL, local_c - mRadius, local_8 - mRadius, fVar3, NULL);
                return;
            }

            DrawCircle(g, local_c - 2.0f, local_8 - 2.0f, mRadius, IMAGE_BIGBALLSHADOW, NULL, 0);
            DrawCircle(g, local_c, local_8, mRadius, IMAGE_BIGBALL, NULL, 0);
        } else {
            if (ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp10,1200", false)) {
                DrawCircle(g, mCenterX, mCenterY, mRadius, IMAGE_BIGBALL, NULL, 0);
                return;
            }
        }
        return;
    }

    if (mPegInfo != NULL) {
        mPegInfo->DrawBall(this, g);
        return;
    }

    if (mUnk0xb4 != NULL) {
        DrawImage(g, mCenterX, mCenterY, 0.0f, g->mIs3D, false);
        return;
    }

    DrawCircle(g, mCenterX, mCenterY, mRadius, IMAGE_DEFINNERPEG, NULL, 0);
    g->SetColorizeImages(true);
    g->SetColor(Color(mUnk0x44));
    DrawCircle(g, mCenterX, mCenterY, mRadius - 1.0f, IMAGE_DEFOUTERPEG, NULL, 0);
    g->SetColorizeImages(false);
}

// FUNCTION: POPCAPGAME1 0x004838f0
void Ball::DrawShadow(Graphics* g)
{
    if (mPhysType == PHYS_3) {
        Rect aRect;
        aRect.mHeight = IMAGE_PEGSHADOW->mHeight;
        aRect.mWidth = IMAGE_PEGSHADOW->mWidth;
        float local_c = (mCenterX - 3.0f) - mRadius;
        float local_8 = (mCenterY - 3.0f) - mRadius;
        bool bVar1 = mMover == NULL;
        if (bVar1) {
            aRect.mWidth -= 2;
            aRect.mHeight -= 2;
        }
        else {
            local_c -= 1.0f;
            local_8 -= 1.0f;
        }

        aRect.mY = (int)bVar1;
        aRect.mX = (int)bVar1;
        
        g->SetColorizeImages(true);
        g->SetColor(Color(ModVal(0,"SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp7,1127",0x90)));
        if (!g->mIs3D) {
            if (mRadius != 10.0f) {
                DrawCircle(g, mCenterX - 3.0f, mCenterY + 3.0f, mRadius, IMAGE_BIGBALLSHADOW, NULL, 0);
            } else if (mMover == NULL) {
                g->DrawImage(IMAGE_PEGSHADOW, (int)local_c, (int)local_8, aRect);
            } else {
                gBallPegImage[8]->Draw(g, local_c, local_8);
            }
        } else {
            if (mRadius != 10.0f) {
                DrawCircle(g, mCenterX - 3.0f, mCenterY + 3.0f, mRadius, IMAGE_BIGBALLSHADOW, NULL, 0);
            } else {
                g->DrawImageF(IMAGE_PEGSHADOW, local_c, local_8, aRect);
            }
        }

        g->SetColorizeImages(false);
        if (mPegInfo != NULL) {
            mPegInfo->DrawGlow(this, g);
        }
    }
}

// FUNCTION: POPCAPGAME1 0x00477070
void Ball::AddedToGame()
{
    mUnk0xf4 = mCenterX;
    mUnk0xf8 = mCenterY;
    mUnk0x134 = mCenterX;
    mUnk0x138 = mCenterY;
}

// FUNCTION: POPCAPGAME1 0x00474e40
SexyVector2 Ball::GetCenter()
{
	return SexyVector2(mCenterX, mCenterY);
}

// FUNCTION: POPCAPGAME1 0x0047df90
float Ball::GetXPos()
{
	return mCenterX;
}

// FUNCTION: POPCAPGAME1 0x004547b0
float Ball::GetYPos()
{
	return mCenterY;
}

// FUNCTION: POPCAPGAME1 0x00477a00
bool Ball::IsCollidableWith(PhysObj* param_1)
{
	if (!mUnk0x18c) {
        if (!mUnk0x140 || param_1->mPhysType != PHYS_BALL) {
            if (mUnk0x24 && param_1->mUnk0x24) {
                return true;
            }
        }
    }
    else if (mUnk0x4c < 11) {
        if (param_1->mPegInfo != NULL && param_1->mLeft != 0 && param_1->mUnk0x24) {
            return true;
        }
    }    

    return false;
}

// FUNCTION: POPCAPGAME1 0x00474dd0
void Ball::SetAbsPos(float x, float y)
{
    SetPos(x, y);
    mUnk0xf4 = mCenterX;
    mUnk0xf8 = mCenterY;
    mUnk0x134 = mCenterX;
    mUnk0x138 = mCenterY;
    mUnk0x104 = mCenterX;
    mUnk0x108 = mCenterY;
}

// FUNCTION: POPCAPGAME1 0x00474fc0
void Ball::SyncBounds()
{
    mLeft = mCenterX - mRadius;
    mRight = mRadius + mCenterX;
    mTop = mCenterY - mRadius;
    mBottom = mRadius + mCenterY;
}

// FUNCTION: POPCAPGAME1 0x004770b0
void Ball::SetRadius(float param_1)
{
    mRadius = param_1;
    SyncBounds();
}

// FUNCTION: POPCAPGAME1 0x00474f00
void Ball::StartFireballSound()
{
    Board* aBoard = GetBoard();
    if ((mUnk0x184 == 0) && (mUnk0x163)) {
        mUnk0x184 = aBoard->mApp->mSoundManager->GetSoundInstance(SOUND_FIREBALLLOOP);
    }

    if (mUnk0x184 != 0) {
        if (!mUnk0x184->IsPlaying()) {
            mUnk0x184->Play(true, true);
        }
    }
}

// FUNCTION: POPCAPGAME1 0x00474f70
void Ball::StopFireballSound()
{
    if (mUnk0x184 != 0) {
        Board* aBoard = GetBoard();
        if (aBoard != NULL) {
            aBoard->mSoundMgr->AddFadeSound(mUnk0x184);
            mUnk0x184 = 0;
        }
    }
}

// FUNCTION: POPCAPGAME1 0x00474fb0
void Ball::SetFireballRadius()
{
    mRadius = 10.0f;
}

// FUNCTION: POPCAPGAME1 0x004770d0
void Ball::SetFireball(bool theIsFireball)
{
    mIsFireball = theIsFireball;
    if (theIsFireball) {
        SetFireballRadius();
        StartFireballSound();
    } else {
        StopFireballSound();
        mRadius = mDefRadius;
    }
}

// FUNCTION: POPCAPGAME1 0x00475200
void Ball::DoNonCollideUpdate()
{
    Translate(mVelocityX, mVelocityY);
}

// FUNCTION: POPCAPGAME1 0x00477a60
void Ball::DrawHat(Graphics* g)
{
    float fVar2 = mVelocityX / ModVal(0,"SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp8,1164",3.0f);
    if ((-1.0f <= fVar2)) {
        if (fVar2 <= 1.0f) {
            fVar2 *= SEXY_PI / 4;
        } else {
            fVar2 = SEXY_PI / 4;
        }
    } else {
        fVar2 = -SEXY_PI / 4;
    }

    Image* aHatImage = IMAGE_HAT;
    if (mUnk0x140) {
        aHatImage = IMAGE_MAGICHAT;
    }

    g->DrawImageRotatedF(aHatImage, (mUnk0x104 + mUnk0x138 - mCenterX) - (aHatImage->mWidth / 2), 
    (mUnk0x108 + mVelocityX - mCenterY - (aHatImage->mHeight / 2)) - ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp9,1168", 0x14), fVar2, NULL);
}

// FUNCTION: POPCAPGAME1 0x00475000
bool Ball::CheckCollision(SexyVector2* param_1, SexyVector2* param_2, float param_3, float* param_4, SexyVector2* param_5)
{
    float fVar3 = (mRadius - 0.01f) + param_3;
    fVar3 = fVar3 * fVar3;

    float fVar1 = mCenterX;
    float fVar2 = mCenterY;
    float fVar4 = param_1->x - fVar1;
    float fVar5 = param_1->y - fVar2;

    if (fVar5 * fVar5 + fVar4 * fVar4 < fVar3) {
        *param_4 = 0.0f;
        param_5->x = param_1->x;
        param_5->y = param_1->y;
        return 1;
    }

    float fVar6 = param_2->x * param_2->x + param_2->y * param_2->y;
    fVar5 = fVar5 * param_2->y + param_2->x * fVar4;
    fVar5 = fVar5 + fVar5;

    float fVar4_dup = param_1->x * fVar1 + param_1->y * fVar2;

    if (0.0f <= fVar5 * fVar5 - fVar6 * 4.0f * (((param_1->y * param_1->y + param_1->x * param_1->x + fVar2 * fVar2 + fVar1 * fVar1) - (fVar4_dup + fVar4_dup)) - fVar3)) {
        double fVar7 = param_2->Magnitude();
        float fVar1_res = (-fVar5 - (float)fVar7) / (fVar6 + fVar6);

        if (fVar1_res < 0.0f) {
            fVar1_res = ((float)fVar7 - fVar5) / (fVar6 + fVar6);
        }

        if ((0.0f < fVar1_res) && (fVar1_res < *param_4)) {
            *param_4 = fVar1_res;
            fVar2 = param_2->y;
            fVar3 = param_1->y;
            param_5->x = param_1->x + param_2->x * fVar1_res;
            param_5->y = fVar3 + fVar1_res * fVar2;
            return 1;
        }
    }

    return 0;
}

// FUNCTION: POPCAPGAME1 0x0047f4c0
bool Ball::CheckCollision(PhysObj* param_1, float param_2, float param_3)
{
	SexyVector2 local_1c = SexyVector2(mCenterX, mCenterY);
    SexyVector2 local_14 = SexyVector2(mVelocityX, mVelocityY);
    SexyVector2 local_c = SexyVector2(0.0f, 0.0f);
    SexyVector2 local_20 = SexyVector2(0.0f, 0.0f);
    SexyVector2 local_2c = SexyVector2(0.0f, 0.0f);
    SexyVector2 local_34 = SexyVector2(0.0f, 0.0f);
    param_3 += mRadius;
    if (param_1->mPhysType == PHYS_POLY) {
        if (((Poly*)param_1)->CheckCollision(&local_1c, &local_14, param_3, &param_2, &local_c, &local_20, &local_34, &local_2c)) {
            return true;
        }
    } else if (param_1->mPhysType == PHYS_3) {
        if (((Ball*)param_1)->CheckCollision(&local_1c, &local_14, param_3, &param_2, &local_c)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: POPCAPGAME1 0x0047a350
void Ball::SetHoleOut(PhysObj* param_1, int param_2)
{
    if (0 < param_2) {
        SetActive(false);
        mUnk0x14c = param_2;
        mUnk0x15c = param_1;
    } else {
        SetAbsPos(GetXPos(), GetYPos());
    }
}

// FUNCTION: POPCAPGAME1 0x00480f50
void Ball::SetHat(bool param_1, bool param_2)
{
    mUnk0x18d = param_1;
    if (!param_2) {
        if (!param_1) {
            if (mUnk0x188 != NULL) {
                Board* aBoard = GetBoard();
                if (aBoard != NULL) {
                    aBoard->RemoveObj(mUnk0x188.get());
                    mUnk0x188->Release();
                }
            }
        }

        Ball* aBall = mUnk0x188.get();
        if (mUnk0x188 == NULL) {
            mUnk0x188 = new Ball(false);
        }
        aBall->mUnk0x18c = true;
        aBall->mIsFireball = true;
        aBall->mUnk0x24 = false;
        aBall->mRadius = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp0,369", 0x14);
        Board* aBoard = GetBoard();
        if (aBoard != NULL) {
            aBoard->AddObj(aBall);
        }
    } else if (param_1) {
        float fVar3;
        if (mCenterX <= 325.0f) {
            fVar3 = mCenterX + 200.0f;
        } else {
            fVar3 = mCenterX - 200.0f;
        }
        mUnk0x104 = fVar3;
        mUnk0x108 = mCenterY - 200.0f;
    } else {
        if (mUnk0x188 != NULL) {
            Board* aBoard = GetBoard();
            if (aBoard != NULL) {
                aBoard->RemoveObj(mUnk0x188.get());
                mUnk0x188->Release();
            }
        }
    }
}

// FUNCTION: POPCAPGAME1 0x00477110
void Ball::DoBallBallCollision(Ball* param_1)
{
    SexyVector2 local_2c(param_1->mCenterX - mCenterX, param_1->mCenterY - mCenterY);
    SexyVector2 local_24 = local_2c.Normalize();
    float fVar5 = (local_24.y * (mVelocityY - param_1->mVelocityY) + local_24.x * (mVelocityX - param_1->mVelocityX)) * 0.95f;
    fVar5 += fVar5;

    float fVar4 = fabsf(fVar5);
    param_1->mUnk0x170 = fVar4;
    mUnk0x170 = fVar4;

    fVar5 = fVar5 * 0.5f;

    param_1->mVelocityX += fVar5 * local_24.x;
    param_1->mVelocityY += fVar5 * local_24.y;
    mVelocityX = local_24.x * -fVar5;
    mVelocityY = local_24.y * -fVar5;

    float fVar1 = (mRadius - param_1->mRadius) - SexyVector2(mCenterX - param_1->mCenterX, mCenterY - param_1->mCenterY).Magnitude();
    if (0.0f < fVar1) {
        local_24 *= fVar1;
        param_1->Translate(local_24.x, local_24.y);
        Translate(-local_24.x, -local_24.y);
    }

    if (mNotifyCollisionFunc != NULL) {
        mNotifyCollisionFunc(this, param_1);
    }
}

// FUNCTION: POPCAPGAME1 0x00477340
void Ball::DoBallPegCollision(Ball* param_1)
{
	float aDx = mCenterX - param_1->mCenterX;
	float aDy = mCenterY - param_1->mCenterY;
	float aDistanceSquared = aDx * aDx + aDy * aDy;
	float aThisRadius = mRadius;
	float anOtherRadius = param_1->mRadius;
	SexyVector2 aNormal = SexyVector2(
		param_1->mCenterX - mCenterX,
		param_1->mCenterY - mCenterY).Normalize();

	float aThisVX = mVelocityX;
	float aThisVY = mVelocityY;
	float anOtherVX = param_1->mVelocityX;
	float anOtherVY = param_1->mVelocityY;
	mUnk0x168 = -aNormal;

	float aBounce = param_1->mUnk0x34;
	float aSlideThreshold = param_1->mUnk0x38;
	if (aBounce == 0.0f)
		aBounce = 0.9f;
	if (aSlideThreshold == 0.0f)
		aSlideThreshold = ModVal(
			0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp1,533", 1.0f);

	float anImpulse = ((aThisVX - anOtherVX) * aNormal.x +
		(aThisVY - anOtherVY) * aNormal.y) * aBounce;
	if (fabs(anImpulse) <= aSlideThreshold)
		mUnk0x148 = 0;
	else
		anImpulse += anImpulse;
	mUnk0x170 = fabs(anImpulse);

	if (!mIsFireball || param_1->mPegInfo.get() == NULL)
	{
		float aResponse = -(anImpulse / 999999995905.0) * 999999995904.0;
		mVelocityX = aThisVX + aResponse * aNormal.x;
		mVelocityY = aThisVY + aResponse * aNormal.y;
		float anOverlap = aThisRadius + anOtherRadius - sqrtf(aDistanceSquared);
		Translate(-anOverlap * aNormal.x, -anOverlap * aNormal.y);
		if (param_1->mUnk0x2b)
			mUnk0xe4 = 0;
	}

	if (mNotifyCollisionFunc != NULL)
		mNotifyCollisionFunc(this, param_1);
}

// FUNCTION: POPCAPGAME1 0x004775b0
void Ball::DoBallCollision(Ball* param_1)
{
	if (mUnk0x140)
	{
		if (param_1->mUnk0x140)
			return;
		param_1->DoBallPegCollision(this);
	}
	else if (param_1->mUnk0x140)
	{
		DoBallPegCollision(param_1);
	}
	else
	{
		DoBallBallCollision(param_1);
	}
}

// FUNCTION: POPCAPGAME1 0x0047a3b0
void Ball::CheckBallCollision(Ball* param_1)
{
    SexyVector2 aDelta(param_1->mCenterX - mCenterX, param_1->mCenterY - mCenterY);
    aDelta = aDelta.Normalize();

    float aThisVX = mVelocityX;
    float aThisVY = mVelocityY;
    float aOtherVX = param_1->mVelocityX;
    float aOtherVY = param_1->mVelocityY;

    float aImpulse = (aDelta.y * (aThisVY - aOtherVY) + aDelta.x * (aThisVX - aOtherVX)) * 0.95f;
    aImpulse += aImpulse;

    float aCollisionSpeed = fabsf(aImpulse);
    param_1->mUnk0x170 = aCollisionSpeed;
    mUnk0x170 = aCollisionSpeed;

    aImpulse *= 0.5f;
    param_1->mVelocityX = aOtherVX + aImpulse * aDelta.x;
    param_1->mVelocityY = aDelta.y * aImpulse + aOtherVY;
    mVelocityX = aThisVX - aDelta.x * aImpulse;
    mVelocityY = aThisVY - aDelta.y * aImpulse;

    float aDx = mCenterX - param_1->mCenterX;
    float aDy = mCenterY - param_1->mCenterY;
    float aDistance = SexyVector2(aDx, aDy).Magnitude();
    float aRadiusSum = mRadius + param_1->mRadius;

    (void)aDistance;
    (void)aRadiusSum;
}

// FUNCTION: POPCAPGAME1 0x004775f0
void Ball::DoLineCollision(
	SexyVector2* param_1,
	PhysObj* param_2,
	SexyVector2* param_3,
	SexyVector2* param_4,
	SexyVector2* param_5,
	SexyVector2* param_6
)
{
	mUnk0x168 = *param_3;
	if (mIsFireball && param_2->mPegInfo.get() != NULL)
	{
		if (mNotifyCollisionFunc != NULL)
			mNotifyCollisionFunc(this, param_2);
		return;
	}

	SetPos(param_4->x, param_4->y);
	SexyVector2 aRelativeVelocity = *param_1 - *param_5;
	float anImpact = -param_3->Dot(aRelativeVelocity - *param_6);
	if (anImpact < 0.0f)
	{
		mUnk0x170 = 0.0f;
		return;
	}
	mUnk0x170 = anImpact;

	float aBounce = param_2->mUnk0x34;
	float aSlideThreshold = param_2->mUnk0x38;
	if (aBounce == 0.0f)
		aBounce = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp2,674", 0.82f);
	if (aSlideThreshold == 0.0f)
		aSlideThreshold = ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\Ball.cpp3,675", 1.4f);
	if (fabs(param_3->x) > 0.99)
		anImpact *= 5.0;

	if (anImpact <= aSlideThreshold)
	{
		mUnk0x148 = 0;
		SexyVector2 aTangent = *param_1 - *param_3 * param_1->Dot(*param_3);
		float aRotationDot = param_3->Dot(*param_6);
		if (aRotationDot <= 0.0f)
			*param_6 = SexyVector2(0.0f, 0.0f);
		else
			*param_6 = *param_3 * aRotationDot;
		mVelocityX = param_5->x + aTangent.x + param_6->x;
		mVelocityY = param_5->y + aTangent.y + param_6->y;
	}
	else
	{
		float aNormalSpeed = param_1->Dot(*param_3);
		if (aNormalSpeed < 0.0f)
			*param_1 = (*param_1 - *param_3 * (aNormalSpeed * 2.0)) * aBounce;

		SexyVector2 anAddedVelocity = (*param_5 + *param_6) * (aBounce + 1.0);
		if (anAddedVelocity.Dot(*param_3) > 0.0f)
			Translate(anAddedVelocity.x, anAddedVelocity.y);
		*param_1 += anAddedVelocity;
		mVelocityX = param_1->x;
		mVelocityY = param_1->y;

		float aMaxSpeed = param_2->mUnk0x3c;
		if (aMaxSpeed > 0.0f &&
			aMaxSpeed * aMaxSpeed < mVelocityX * mVelocityX + mVelocityY * mVelocityY)
		{
			SexyVector2 aVelocity = SexyVector2(mVelocityX, mVelocityY).Normalize() * aMaxSpeed;
			mVelocityX = aVelocity.x;
			mVelocityY = aVelocity.y;
		}
	}

	if (param_2->mUnk0x2b)
		mUnk0xe4 = 0;
	if (mNotifyCollisionFunc != NULL)
		mNotifyCollisionFunc(this, param_2);
}

// FUNCTION: POPCAPGAME1 0x0047f160
bool Ball::DoCollideUpdate(std::vector<PhysObj*>* param_1, SexyVector2* param_2)
{
	if (mUnk0x140 || (!mUnk0x24 && !mUnk0x18c))
		return false;

	float aRemainingTime = 1.0f;
	float aHitTime = 1.0f;
	mUnk0x141 = true;
	bool didCollide = false;
	Line::mAllowKissCollision = true;
	int anIteration = 0;

	while (true)
	{
		SexyVector2 aPosition(mCenterX, mCenterY);
		SexyVector2 aVelocity(mVelocityX, mVelocityY);
		SexyVector2 aHitPoint(0.0f, 0.0f);
		SexyVector2 aHitNormal(0.0f, 0.0f);
		SexyVector2 aHitVelocity(0.0f, 0.0f);
		SexyVector2 anAngularVelocity(0.0f, 0.0f);
		PhysObj* aHitObject = NULL;

		for (size_t i = 0; i < param_1->size(); i++)
		{
			PhysObj* anObject = (*param_1)[i];
			bool didHit = false;
			if (anObject->mPhysType == PHYS_LINE)
			{
				didHit = ((Line*) anObject)->CheckCollision(
					&aPosition, &aVelocity, mRadius, &aHitTime,
					&aHitPoint, &aHitNormal, &aHitVelocity, true);
				if (didHit)
					anAngularVelocity = SexyVector2(0.0f, 0.0f);
			}
			else if (anObject->mPhysType == PHYS_POLY)
			{
				didHit = ((Poly*) anObject)->CheckCollision(
					&aPosition, &aVelocity, mRadius, &aHitTime,
					&aHitPoint, &aHitNormal, &aHitVelocity, &anAngularVelocity);
			}
			else if (anObject->mPhysType == PHYS_3)
			{
				didHit = ((Ball*) anObject)->CheckCollision(
					&aPosition, &aVelocity, mRadius, &aHitTime, &aHitPoint);
			}

			if (didHit)
				aHitObject = anObject;
		}

		if (aHitObject == NULL)
			break;

		if (!mIsFireball || aHitObject->mPegInfo.get() == NULL)
		{
			mUnk0x142 = true;
			mUnk0x165 = true;
			didCollide = true;
			if (param_2 != NULL && anIteration == 0)
				*param_2 = aHitPoint;

			if (aHitObject->mPhysType == PHYS_3)
			{
				SetPos(aHitPoint.x, aHitPoint.y);
				DoBallCollision((Ball*) aHitObject);
			}
			else
			{
				DoLineCollision(
					&aVelocity, aHitObject, &aHitNormal,
					&aHitPoint, &aHitVelocity, &anAngularVelocity);
			}

			mUnk0x134 = mCenterX;
			mUnk0x138 = mCenterY;
			aRemainingTime -= aHitTime;
			aHitTime = aRemainingTime;
		}
		else
		{
			if (mNotifyCollisionFunc != NULL)
				mNotifyCollisionFunc(this, aHitObject);
			for (std::vector<PhysObj*>::iterator it = param_1->begin(); it != param_1->end(); ++it)
			{
				if (*it == aHitObject)
				{
					param_1->erase(it);
					break;
				}
			}
		}

		anIteration++;
		if (anIteration > 19)
			return didCollide;
	}

	mCenterX += aRemainingTime * mVelocityX;
	mCenterY += aRemainingTime * mVelocityY;
	return didCollide;
}
