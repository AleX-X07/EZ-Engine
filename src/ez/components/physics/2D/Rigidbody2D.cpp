#include "ez/components/physics/2D/Rigidbody2D.h"

ez::components::physics::Rigidbody2D::Rigidbody2D(ez::GameObject* owner) : ez::Component(owner) 
{
    
    Restitution = std::clamp(Restitution, 0.f, 1.f);
}

void ez::components::physics::Rigidbody2D::Update(float dt, systeme::Systeme& m_systeme)
{
    CreateInerties();
    
    GetOwner()->GetTransform().m_position += LineareVelocity * dt;
    GetOwner()->GetTransform().m_rotation += maths::RadToDegree(AngularVelocity) * dt;
}

ez::data::Transform2D& ez::components::physics::Rigidbody2D::GetTransform()
{
    return m_transform;
}
