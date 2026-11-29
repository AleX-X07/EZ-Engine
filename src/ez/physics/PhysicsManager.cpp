#include "ez/physics/PhysicsManager.h"

#include <ez/components/physics/Rigidbody.h>
#include <ez/components/physics/BoxCollider.h>

void ez::physics::PhysicsManager::SetObjectWithCollider()
{
	m_collider.clear();
	if (m_scene)
	{
		for (auto& obj : m_scene->GetListObject())
		{
			if (obj->GetComponent<ez::components::physics::Rigidbody>())
			{
				m_collider.push_back(obj);
			}
		}
	}
}

void ez::physics::PhysicsManager::SetScene(ez::GameScene* scene)
{
	m_scene = scene;
	SetObjectWithCollider();
}

void ez::physics::PhysicsManager::ResolveCollisionAABB(GameObject& obj, GameObject& other)
{
	auto* obj_comp = obj.GetComponent<ez::components::physics::BoxCollider>();
	auto* other_comp = other.GetComponent<ez::components::physics::BoxCollider>();

	auto& m_pos = obj.GetTransform().m_position;
	auto m_size = obj_comp->GetRectangle().GetSize();

	if (obj_comp && other_comp)
	{
		auto m_target_pos = other_comp->GetRectangle().GetPosition();
		auto m_target_size = other_comp->GetRectangle().GetSize();

		auto distX = m_pos.x - m_target_pos.x;
		auto distY = m_pos.y - m_target_pos.y;

		float overlapX = (m_size.x / 2.f) + (m_target_size.x / 2.f) - std::abs(distX);
		float overlapY = (m_size.y / 2.f) + (m_target_size.y / 2.f) - std::abs(distY);

		if (overlapX <= 0 || overlapY <= 0) return;

		if (overlapX < overlapY)
		{
			if (distX > 0)
			{
				m_pos.x = m_target_pos.x + (m_target_size.x / 2.f) + (m_size.x / 2.f);
			}
			else
			{
				m_pos.x = m_target_pos.x - (m_target_size.x / 2.f) - (m_size.x / 2.f);
			}
		}
		else
		{
			if (distY > 0)
			{
				m_pos.y = m_target_pos.y + (m_target_size.y / 2.f) + (m_size.y / 2.f);
			}
			else
			{
				m_pos.y = m_target_pos.y - (m_target_size.y / 2.f) - (m_size.y / 2.f);
			}
		}
	}
}

void ez::physics::PhysicsManager::Update(float dt, systeme::Systeme& m_systeme)
{
	if (!m_collider.empty())
	{
		for (auto& col : m_collider)
		{
			auto* comp = col->GetComponent<ez::components::physics::Rigidbody>();
			if (auto* box = dynamic_cast<ez::components::physics::BoxCollider*>(comp))
			{
				for (auto& other : m_collider)
				{
					if (col == other)
					{
						continue;
					}

					if (box->isStatic)
					{
						continue;
					}

					if (box->CheckCollisionAABB(*other))
					{
						auto* o_comp = other->GetComponent<ez::components::physics::BoxCollider>();
						if (box->isStatic && o_comp->isStatic)
						{
							continue;
						}
						ResolveCollisionAABB(*box->GetOwner(), *other);
					}
				}
			}
		}
	}
}
