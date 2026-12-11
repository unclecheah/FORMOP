#include "CollisionDetection.h"

bool OverlapCircle2Circle(const Vector3& pos1, float r1, const Vector3& pos2, float r2)
{
	return false;
}

bool OverlapCircle2Circle(PhysicsObject& circle1, float r1, PhysicsObject& circle2, float r2, CollisionData& cd)
{
	return false;
}

bool OverlapAABB2AABB(const Vector3& min1, const Vector3& max1,
					  const Vector3& min2, const Vector3& max2)
{
	return false;
}

bool OverlapAABB2AABB(PhysicsObject& box1, float w1, float h1,
					  PhysicsObject& box2, float w2, float h2, CollisionData& cd)
{
	return false;
}

bool OverlapCircle2Line(const Vector3& circlePos, float radius,
						const Vector3& lineStart,
						const Vector3& lineEnd)
{
	return false;
}

bool OverlapCircle2OBB(PhysicsObject& circle, float radius, PhysicsObject& box, float w, float h, CollisionData& cd)
{
	return false;
}

void ResolveCircle2StaticLine(PhysicsObject& ball, float radius, const Vector3& lineStart, const Vector3& lineEnd)
{
}

void ResolveCollision(CollisionData& cd)
{
}
