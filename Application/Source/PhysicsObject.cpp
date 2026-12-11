#include "PhysicsObject.h"

PhysicsObject::PhysicsObject()
	: pos{}, vel{}, accel{}, mass(1.f), m_totalForces{},
	  angularVel{}, angleDeg{}, bounciness{1.f}
{
}

void PhysicsObject::AddForce(const Vector3& force)
{
	//TODO
}

void PhysicsObject::AddImpulse(const Vector3& impulse)
{
	//TODO
}

void PhysicsObject::UpdatePhysics(float dt)
{
	vel += accel * dt;
	pos += vel * dt;
}
