#include "CollisionMgr.h"

#include "Ball.h"
#include "Hole.h"
#include "PhysObj.h"

#include <algorithm>
#include <cstddef>

using namespace Sexy;

// TEMPLATE: POPCAPGAME1 0x004baa10
// std::_Tree<std::_Tmap_traits<int,Sexy::MemoryImage *,std::greater<int>,std::allocator<std::pair<int const ,Sexy::MemoryImage *> >,1> >::_Buynode(void)

// FUNCTION: POPCAPGAME1 0x0044d870
CollisionMgr::CollisionMgr() : mUnk0x30(0), mUnk0x34(0)
{
	mUnk0x0 = false;
	mUnk0x78 = false;
}

// TEMPLATE: POPCAPGAME1 0x0041feb0
// std::vector<std::pair<Sexy::SmartPtr<Sexy::RefCount>,Sexy::SmartPtr<Sexy::RefCount> >,std::allocator<std::pair<Sexy::SmartPtr<Sexy::RefCount>,Sexy::SmartPtr<Sexy::RefCount> > > >::_Tidy

// TEMPLATE: POPCAPGAME1 0x00408ec0
// std::pair<Sexy::SmartPtr<Sexy::RefCount>,Sexy::SmartPtr<Sexy::RefCount> >::~pair<Sexy::SmartPtr<Sexy::RefCount>,Sexy::SmartPtr<Sexy::RefCount> >

// FUNCTION: POPCAPGAME1 0x00423fa0
CollisionMgr::~CollisionMgr()
{
}

// FUNCTION: POPCAPGAME1 0x00443660
void CollisionMgr::RemoveObj(PhysObj* param_1, std::vector<EndPoint>* param_2)
{
	int anIndex = 0;
	while (anIndex < (int) param_2->size()) {
		if ((*param_2)[anIndex].mObject == param_1) {
			param_2->erase(param_2->begin() + anIndex);
		}
		else {
			++anIndex;
		}
	}
}

// FUNCTION: POPCAPGAME1 0x004465a0
void CollisionMgr::RemoveObj(PhysObj* param_1)
{
	RemoveObj(param_1, &mObjects1);
	RemoveObj(param_1, &mObjects2);
	std::set<std::pair<PhysObj*, PhysObj*>>::iterator anItr = mCollisions.begin();
	while (anItr != mCollisions.end()) {
		if (anItr->first == param_1 || anItr->second == param_1) {
			mCollisions.erase(anItr++);
		}
		else {
			++anItr;
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0044b1e0
void CollisionMgr::SortEndPoints(std::vector<EndPoint>* param_1)
{
	if (param_1 == NULL || param_1->empty()) {
		return;
	}

	for (int i = 0; i < (int)param_1->size(); ++i) {
		int j = i;
		while (j > 0 && (*param_1)[j].mValue1 < (*param_1)[j - 1].mValue1) {
			EndPoint& aEndPoint1 = (*param_1)[j];
			EndPoint& aEndPoint2 = (*param_1)[j - 1];
			
			if (!aEndPoint2.mValue2 && aEndPoint1.mValue2) {
				PhysObj* aPhysObj1 = aEndPoint2.mObject;
				PhysObj* aPhysObj2 = aEndPoint1.mObject;

				if (aPhysObj1->mPhysType == PHYS_BALL && aPhysObj2->mPhysType == PHYS_BALL) {
					if (aPhysObj1->mCurSortId < aPhysObj2->mCurSortId) {
						mCollisions.erase(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj1, aPhysObj2));
					}
					else {
						mCollisions.erase(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj2, aPhysObj1));
					}
				} else if (aPhysObj1->mPhysType == PHYS_BALL) {
					mCollisions.erase(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj1, aPhysObj2));
				} else if (aPhysObj2->mPhysType == PHYS_BALL) {
					mCollisions.erase(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj2, aPhysObj1));
				}
			} else if (aEndPoint2.mValue2 && !aEndPoint1.mValue2) {
				PhysObj* aPhysObj1 = aEndPoint2.mObject;
				PhysObj* aPhysObj2 = aEndPoint1.mObject;

				Ball* aBall = (aPhysObj1->mPhysType == PHYS_BALL) ? static_cast<Ball*>(aPhysObj1) : NULL;
                PhysObj* aOtherPhysObj = (aPhysObj1->mPhysType == PHYS_BALL) ? aPhysObj2 : aPhysObj1;

                if (aBall != NULL && aBall->FUN_004326e0(aOtherPhysObj)) {
                    if (aPhysObj1->mPhysType == PHYS_BALL && aPhysObj2->mPhysType == PHYS_BALL) {
                        if (aPhysObj1->mCurSortId < aPhysObj2->mCurSortId) {
                            mCollisions.insert(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj1, aPhysObj2));
                        } else {
                            mCollisions.insert(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj2, aPhysObj1));
                        }
                    } else {
                        mCollisions.insert(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(aPhysObj1, aPhysObj2));
                    }
                }
			}

			EndPoint aTemp = aEndPoint1;
            aEndPoint1 = aEndPoint2;
            aEndPoint2 = aTemp;

			--j;
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00446560
void CollisionMgr::Clear()
{
	mCollisions.clear();
	mObjects1.clear();
	mObjects2.clear();
}

// TEMPLATE: POPCAPGAME1 0x0043f7c0
// std::_Lower_bound<Sexy::CollisionMgr::EndPoint *,Sexy::CollisionMgr::EndPoint,int>

// TEMPLATE: POPCAPGAME1 0x004b0ca0
// std::vector<Sexy::CollisionMgr::EndPoint,std::allocator<Sexy::CollisionMgr::EndPoint> >::insert

// FUNCTION: POPCAPGAME1 0x0044d920
void CollisionMgr::AddObj(PhysObj* param_1, float param_2, float param_3, std::vector<EndPoint>* param_4)
{
	EndPoint aEndPoint1;
	aEndPoint1.mObject = param_1;
	aEndPoint1.mValue1 = param_2;
	aEndPoint1.mValue2 = true;

	EndPoint aEndPoint2;
	aEndPoint2.mObject = param_1;
	aEndPoint2.mValue1 = param_3;
	aEndPoint2.mValue2 = false;

	std::vector<EndPoint>::iterator anItr;

	anItr = std::lower_bound(param_4->begin(), param_4->end(), aEndPoint1);
	param_4->insert(anItr, aEndPoint1);
	anItr = std::lower_bound(param_4->begin(), param_4->end(), aEndPoint2);
	param_4->insert(anItr, aEndPoint2);
}

// FUNCTION: POPCAPGAME1 0x0044d9d0
void CollisionMgr::AddObj(PhysObj* param_1)
{
	for (std::vector<EndPoint>::iterator anItr = mObjects1.begin(); anItr != mObjects1.end(); ++anItr) {
		if (anItr->mObject != NULL) {
			PhysObj* aPhysObj = anItr->mObject;
			if (param_1->mPhysType == PHYS_BALL) {
				if (
					aPhysObj->mPhysType != PHYS_BALL ||
					(
						static_cast<Ball*>(aPhysObj)->mUnk0x163 &&
						static_cast<Ball*>(param_1)->mUnk0x163 &&
						param_1->FUN_004326e0(aPhysObj)
					)
				) {
					std::vector<std::pair<PhysObj*, PhysObj*>>::value_type aPair;
					if (aPhysObj->mPhysType == PHYS_BALL) {
						if (param_1->mCurSortId < aPhysObj->mCurSortId) {
							aPair.first = param_1;
							aPair.second = aPhysObj;
						}
						else {
							aPair.first = aPhysObj;
							aPair.second = param_1;
						}
					}
					else {
						aPair.first = param_1;
						aPair.second = aPhysObj;
					}
					mCollisions.insert(aPair);
				}
			}
			else if (aPhysObj->mPhysType == PHYS_BALL && param_1->FUN_004326e0(aPhysObj)) {
				mCollisions.insert(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(param_1, aPhysObj));
			}
		}
	}

	AddObj(param_1, param_1->mLeft, param_1->mTop, &mObjects1);
	AddObj(param_1, param_1->mTop, param_1->mBottom, &mObjects2);
}

// FUNCTION: POPCAPGAME1 0x0045ad30
void CollisionMgr::NotifyCollision(PhysObj* param_1, PhysObj* param_2)
{
	if (param_1->mPhysType == PHYS_BALL || param_2->mPhysType == PHYS_BALL) {
		if (param_1->mPhysType == PHYS_BALL) {
			mUnk0x48.push_back(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(param_1, param_2));
		}
		else {
			mUnk0x48.push_back(std::vector<std::pair<PhysObj*, PhysObj*>>::value_type(param_2, param_1));
		}
	}
}

// FUNCTION: POPCAPGAME1 0x0045add0
void CollisionMgr::Update(bool param_1)
{
	mUnk0x38.resize(0);
	if (param_1) {
		PhysObj::mNotifyCollisionFunc = NULL;
		PhysObj::mNotifyCollisionData = NULL;
		mUnk0x48.clear();
	}

	SortEndPoints(&mObjects1);
	SortEndPoints(&mObjects2);

	Ball* aBall = NULL;
	for (std::set<std::pair<PhysObj*, PhysObj*>>::iterator anItr = mCollisions.begin(); anItr != mCollisions.end(); ++anItr) {
		PhysObj* aPhysObj1 = anItr->first;
		PhysObj* aPhysObj2 = anItr->second;

		aBall = static_cast<Ball*>(aPhysObj1);

		if (aBall != NULL && aBall != mUnk0x34) {
			aBall->DoCollideUpdate(&mUnk0x38, NULL);
			mUnk0x38.clear();
		}
		mUnk0x34 = aBall;

		if (!aPhysObj1->IsCollidableWith(aPhysObj2)) {
			continue;
		}

		switch (aPhysObj2->mPhysType) {
		case PHYS_HOLE:
			static_cast<Hole*>(aPhysObj2)->CheckCollision(aBall);
			break;
		case PHYS_BALL:
			static_cast<Ball*>(aPhysObj2)->CheckBallCollision(aBall);
			break;
		case PHYS_3:
		case PHYS_LINE:
		case PHYS_POLY:
			mUnk0x38.push_back(aPhysObj2);
			break;
		default:
			break;
		}
	}

	if (aBall != NULL) {
		aBall->DoCollideUpdate(&mUnk0x38, NULL);
		mUnk0x38.clear();
	}

	PhysObj::mNotifyCollisionFunc = NULL;
}

// FUNCTION: POPCAPGAME1 0x00454dc0
void CollisionMgr::BeginUpdateOneBall(Ball* theBall)
{
	float aSeventyFive = (float) ModVal(0, "SEXY_SEXYMODVALc:\\gamesrc\\cpp\\thunderball\\CollisionMgr.cpp81,266", 0x4b);

	float aLeftMinus = theBall->mLeft - aSeventyFive;
	float aRightPlus = theBall->mRight + aSeventyFive;
	float aTopMinus = theBall->mTop - aSeventyFive;
	float aBottomPlus = aSeventyFive + theBall->mBottom;

	mUnk0x68.resize(0);      

	this->mUnk0x58 = aLeftMinus;
	this->mUnk0x5C = aRightPlus;
	this->mUnk0x60 = aTopMinus;
	this->mUnk0x64 = aBottomPlus;

	if (mUnk0x78) {
		for (std::vector<EndPoint>::iterator anIter = mObjects1.begin(); anIter != mObjects1.end(); ++anIter) {
			EndPoint& anEndPoint = *anIter;
			if (!anEndPoint.mValue2) {
				PhysObj* aPhysObj = anEndPoint.mObject;
				// This is the same check as below except for the first condition.
				if (
					aPhysObj->mPegInfo.get() == NULL &&
					aPhysObj->mLeft <= aRightPlus &&
					aPhysObj->mRight >= aLeftMinus &&
					aPhysObj->mTop <= aBottomPlus &&
					aPhysObj->mBottom >= aTopMinus
				) {
					mUnk0x68.push_back(aPhysObj);
				}
			}
		}
	} else {
		for (std::vector<EndPoint>::iterator anIter = mObjects1.begin(); anIter != mObjects1.end(); ++anIter) {
			EndPoint& anEndPoint = *anIter;
			if (!anEndPoint.mValue2) {
				PhysObj* aPhysObj = anEndPoint.mObject;
				if (
					aPhysObj->mLeft <= aRightPlus &&
					aPhysObj->mRight >= aLeftMinus &&
					aPhysObj->mTop <= aBottomPlus &&
					aPhysObj->mBottom >= aTopMinus
				) {
					mUnk0x68.push_back(aPhysObj);
				}
			}
		}
	}
}

// FUNCTION: POPCAPGAME1 0x00454f90
void CollisionMgr::UpdateOneBall(Ball* theBall, SexyVector2* theVec)
{
	mUnk0x38.resize(0);

	if (
		theBall->mRight > mUnk0x5C || theBall->mLeft < mUnk0x58
		|| theBall->mTop < mUnk0x60 || theBall->mBottom > mUnk0x64
	) {
		BeginUpdateOneBall(theBall);
	}

	// isCollided? never gets used though.
	bool local_11 = false;

	std::map<PhysObj*, PhysObj*> aMap;
	// UNUSED? Two maps are initialized in the orig, so keeping this for better matching for now.
	std::map<PhysObj*, PhysObj*> aMap2;

	for (std::vector<PhysObj*>::iterator anIter = mUnk0x68.begin(); anIter != mUnk0x68.end(); ++anIter) {
		PhysObj* aPhysObj = *anIter;

		if (
			aPhysObj->mUnk0x24 &&
			aPhysObj->mLeft <= theBall->mRight &&
			aPhysObj->mRight >= theBall->mLeft &&
			aPhysObj->mTop <= theBall->mBottom &&
			aPhysObj->mBottom >= theBall->mTop
		) {
			switch (aPhysObj->mPhysType) {
			case PHYS_3: {
				CollisionPair CStack_30 = CollisionPair::CollisionPair(theBall, aPhysObj);
				aMap[CStack_30.first] = CStack_30.second;
				break;
			}
			case PHYS_LINE:
			case PHYS_POLY: {
				CollisionPair CStack_38 = CollisionPair::CollisionPair(theBall, aPhysObj);
				aMap[CStack_38.first] = CStack_38.second;
				break;
			}
			case PHYS_HOLE: {
				Hole* hole = static_cast<Hole*>(aPhysObj);
				if (
					hole->mUnk0xe4 != NULL && hole->CheckCollision(theBall)
				) {
					mUnk0x0 = true;
					theBall->SetHoleOut(hole->mUnk0xe4, 0);
					if (
						(aPhysObj->mMover != NULL && aPhysObj->mUnk0x26) ||
						(hole->mUnk0xe4->mMover != NULL && hole->mUnk0xe4->mUnk0x26)
					) {
						local_11 = 1;
						if (theVec != NULL) {
							// TODO probably need (mCenterX,mCenterY) to be a SexyVector2.
							float local_24 = theBall->mCenterY;
							theVec->x = theBall->mCenterX;
							theVec->y = local_24;
						}
					}
				}
				break;
			}
			}
		}
	}

	for (std::map<PhysObj*, PhysObj*>::iterator anIter = aMap.begin(); anIter != aMap.end(); ++anIter) {
		if (theBall->CheckBallCollision(static_cast<Ball*>(anIter->second))) {
			local_11 = true;
		}
	}

	for (std::map<PhysObj*, PhysObj*>::iterator anIter = aMap.begin(); anIter != aMap.end(); ++anIter) {
		mUnk0x38.push_back(anIter->first);
	}

	if (
		!mUnk0x38.empty() &&
		theBall->DoCollideUpdate(&mUnk0x38, theVec)
	) {
		local_11 = true;
	}

	if (theBall->mUnk0x141 == false) {
		theBall->DoNonCollideUpdate();
	}
}

// FUNCTION: POPCAPGAME1 0x00432740
CollisionPair::CollisionPair(PhysObj* a, PhysObj* b)
{
	if (
		a->mPhysType == PHYS_BALL &&
		(b->mPhysType != PHYS_BALL || (a->mCurSortId < b->mCurSortId))
	) {
		mFirst = a;
		mSecond = b;
	} else {
		this->second = a;
		this->first = b;
	}
}

// FUNCTION: POPCAPGAME1 0x00432780
bool CollisionPair::operator<(const CollisionPair& other) const
{
    if (mFirst == other.mFirst) {
        if (mSecond->mPhysType != other.mSecond->mPhysType) {
            return mSecond->mPhysType < other.mSecond->mPhysType;
        }
        return mSecond->mCurSortId < other.mSecond->mCurSortId;
    }

    return mFirst->mCurSortId < other.mFirst->mCurSortId;
}