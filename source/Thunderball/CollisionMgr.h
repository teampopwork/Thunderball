#ifndef __COLLISION_MGR_H__
#define __COLLISION_MGR_H__

#include <SexyAppFramework/SmartPtr.h>

#include <set>
#include <utility>
#include <vector>

namespace Sexy
{
class Ball;
class PhysObj;
class SexyVector2;


// Maybe this actually wants to be an std::pair instead.
class CollisionPair {
public:
	PhysObj* mFirst;
	PhysObj* mSecond;

	CollisionPair(PhysObj* a, PhysObj* b);
	bool operator<(const CollisionPair& other) const;
};

class CollisionMgr {
public:
	struct EndPoint {
		PhysObj* mObject;
		float mValue1;
		bool mValue2;

		bool operator<(const EndPoint& other) const {
        	return this->mValue1 < other.mValue1;
    	}
	};

	bool mUnk0x0;
	std::vector<EndPoint> mObjects1;
	std::vector<EndPoint> mObjects2;
	std::set<std::pair<PhysObj*, PhysObj*> > mCollisions;
	int mUnk0x30;
	Ball* mUnk0x34;
	std::vector<PhysObj*> mUnk0x38;
	std::vector<std::pair<RefCountPtr, RefCountPtr> > mUnk0x48;
	float mUnk0x58;
	float mUnk0x5C;
	float mUnk0x60;
	float mUnk0x64;
	std::vector<PhysObj*> mUnk0x68;
	bool mUnk0x78;

	CollisionMgr();
	~CollisionMgr();

	void RemoveObj(PhysObj* param_1, std::vector<EndPoint>* param_2);
	void RemoveObj(PhysObj* param_1);
	void SortEndPoints(std::vector<EndPoint>* param_1);
	void Clear();
	void AddObj(PhysObj* param_1, float param_2, float param_3, std::vector<EndPoint>* param_4);
	void AddObj(PhysObj* param_1);
	void NotifyCollision(PhysObj* param_1, PhysObj* param_2);
	void Update(bool param_1);
	void BeginUpdateOneBall(Ball* param_1);
	bool UpdateOneBall(Ball* param_1, SexyVector2* param_2);
};

} // namespace Sexy

#endif // __COLLISION_MGR_H__
