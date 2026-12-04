#include "ez/physics/PhysicsManager.h"

#include <ez/components/physics/2D/Rigidbody2D.h>
#include <ez/components/physics/2D/BoxCollider2D.h>

void ez::physics::PhysicsManager::SetScene(ez::GameScene* scene)
{
	m_scene = scene;
	SetObjectWithCollider();
}

void ez::physics::PhysicsManager::Update(float dt, systeme::Systeme& m_systeme)
{
	if (!m_collider.empty())
	{
		for (auto& col : m_collider)
		{
			auto* box = col->GetComponent<ez::components::physics::BoxCollider2D>();

			if (!box || box->isStatic)
			{
				continue;
			}
			
			for (auto& other : m_collider)
			{
				if (col == other)
				{
					continue;
				}

				if (CheckCollisionAABB(*box->GetOwner(), *other))
				{
					if (CheckCollisionOBB(*box->GetOwner(), *other))
					{
						std::cout << "test" << std::endl;
					}
				}
				else
				{
					continue;
				}
			}	
		}
	}
}

void ez::physics::PhysicsManager::SetObjectWithCollider()
{
	m_collider.clear();
	if (m_scene)
	{
		for (auto& obj : m_scene->GetListObject())
		{
			if (obj->GetComponent<ez::components::physics::Rigidbody2D>())
			{
				m_collider.push_back(obj);
			}
		}
	}
}

maths::TVecteur2<float> ez::physics::PhysicsManager::MaxPoint(std::vector<maths::TVecteur2<float>>& tab)
{
	maths::TVecteur2<float> res = tab[0];
	for (auto& v : tab)
	{
		res.x = std::max(res.x,v.x);
		res.y = std::max(res.y,v.y);
	}
	return res;
}

maths::TVecteur2<float> ez::physics::PhysicsManager::MinPoint(std::vector<maths::TVecteur2<float>>& tab)
{
	maths::TVecteur2<float> res = tab[0];
	for (auto& v : tab)
	{
		res.x = std::min(res.x, v.x);
		res.y = std::min(res.y, v.y);
	}
	return res;
}

bool ez::physics::PhysicsManager::SeparatedAxisTheorem(GameObject& obj, GameObject& other, CollideData& res)
{
	auto m_box = obj.GetComponent<ez::components::physics::BoxCollider2D>();
	auto t_box = other.GetComponent<ez::components::physics::BoxCollider2D>();

	auto& m_ver = m_box->GetShape().GetVertices();
	auto& t_ver = t_box->GetShape().GetVertices();

	auto& m_norm = m_box->GetShape().GetNormales();
	auto& t_norm = t_box->GetShape().GetNormales();

	std::unordered_map<ez::components::physics::BoxCollider2D*,maths::TVecteur2<float>> tab;

	for (size_t i = 0; i < m_norm.size(); i++)
	{
		tab[m_box] = m_norm[i];
	}

	for (size_t i = 0; i < t_norm.size(); i++)
	{
		tab[t_box] = t_norm[i];
	}

	for (auto& [k,e] : tab)
	{
		float m_max = e.DotProduct(m_ver[0]);
		float m_min = e.DotProduct(m_ver[0]);

		float t_max = e.DotProduct(t_ver[0]);
		float t_min = e.DotProduct(t_ver[0]);

		for (auto& v : m_ver)
		{
			auto point = e.DotProduct(v);
			m_max = std::max(m_max, point);
			m_min = std::min(m_min, point);
		}

		for (auto& v : t_ver)
		{
			auto point = e.DotProduct(v);
			t_max = std::max(t_max, point);
			t_min = std::min(t_min, point);
		}

		if (m_max > t_min && m_min < t_max)
		{
			float val = t_max - m_min;
			if (val < res.depth)
			{
				res.target = k;
				res.normal_collide = &e;
			}
			continue;
		}
		else
		{
			return false;
		}
	}
	return true;
}

bool ez::physics::PhysicsManager::CheckCollisionAABB(GameObject& obj, GameObject& other)
{
	auto m_box = obj.GetComponent<ez::components::physics::BoxCollider2D>();
	auto t_box = other.GetComponent<ez::components::physics::BoxCollider2D>();

	if (!m_box || !t_box || !m_box->isActive || !t_box->isActive)
	{
		return false;
	}

	auto& m_tab = m_box->GetShape().GetVertices();
	auto& t_tab = t_box->GetShape().GetVertices();

	maths::TVecteur2<float> m_min = MinPoint(m_tab);
	maths::TVecteur2<float> m_max = MaxPoint(m_tab);

	maths::TVecteur2<float> t_min = MinPoint(t_tab);
	maths::TVecteur2<float> t_max = MaxPoint(t_tab);

	return m_min.x < t_max.x &&
		m_max.x > t_min.x &&
		m_min.y < t_max.y &&
		m_max.y > t_min.y;
}

bool ez::physics::PhysicsManager::CheckCollisionOBB(GameObject& obj, GameObject& other)
{
	return SeparatedAxisTheorem(obj,other,data);
}

void ez::physics::PhysicsManager::ResolveCollision(GameObject& obj, GameObject& other)
{
	
}