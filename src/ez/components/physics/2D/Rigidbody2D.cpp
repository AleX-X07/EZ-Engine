#include "ez/components/physics/2D/Rigidbody2D.h"

ez::components::physics::Rigidbody2D::Rigidbody2D(ez::GameObject* owner) : ez::Component(owner) 
{
}

void ez::components::physics::Rigidbody2D::Update(float dt, systeme::Systeme& m_systeme)
{
    Restitution = std::clamp(Restitution, 0.f, 1.f);
    
    m_transform.m_position += LineareVelocity * dt;
    m_transform.m_rotation += AngularVelocity * dt;
    
    GetOwner()->GetTransform().m_position += LineareVelocity * dt;
    GetOwner()->GetTransform().m_rotation += AngularVelocity * dt;
}

ez::data::Transform2D& ez::components::physics::Rigidbody2D::GetTransform()
{
    return m_transform;
}
