#include "ez/physics/PhysicsManager.h"

#include <limits>
#include <map>

#include <ez/components/physics/2D/Rigidbody2D.h>
#include <ez/components/physics/2D/BoxCollider2D.h>

#include <ez/rendering/DrawRequest.h>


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
			
			Gravity(dt, *col);
			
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
						//std::cout << "test" << std::endl;
						ResolveCollision(dt);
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

void ez::physics::PhysicsManager::Imgui()
{
	if (ImGui::TreeNode("Physics"))
	{
		ImGui::Checkbox("Physics", &gravity);
		ImGui::TreePop();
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
	data.Reset();
	auto m_box = obj.GetComponent<ez::components::physics::BoxCollider2D>();
	auto t_box = other.GetComponent<ez::components::physics::BoxCollider2D>();

	auto& m_ver = m_box->GetShape().GetVertices();
	auto& t_ver = t_box->GetShape().GetVertices();
	
	auto& m_norm = m_box->GetShape().GetNormales();
	auto& t_norm = t_box->GetShape().GetNormales();

	std::unordered_multimap<ez::components::physics::BoxCollider2D*,maths::TVecteur2<float>*> tab;

	for (size_t i = 0; i < m_norm.size(); i++)
	{
		tab.emplace(m_box, &m_norm[i]);
	}

	for (size_t i = 0; i < t_norm.size(); i++)
	{
		tab.emplace(t_box, &t_norm[i]);
	}
	
	for (auto& [k,n] : tab)
	{
		float m_max = n->DotProduct(m_ver[0]);
		float m_min = n->DotProduct(m_ver[0]);
		
		float t_max = n->DotProduct(t_ver[0]);
		float t_min = n->DotProduct(t_ver[0]);

		for (auto& e : m_ver)
		{
			auto point = n->DotProduct(e);
			m_max = std::max(m_max, point);
			m_min = std::min(m_min, point);
		}

		for (auto& e : t_ver)
		{
			auto point = n->DotProduct(e);
			t_max = std::max(t_max, point);
			t_min = std::min(t_min, point);
		}

		if (m_max > t_min && m_min < t_max)
		{
			maths::TVecteur2<float> vec;
			auto tr = m_box->GetOwner()->GetTransform().m_position + m_box->m_transform.m_position; 
			auto tr2 = t_box->GetOwner()->GetTransform().m_position + t_box->m_transform.m_position;
			if (k != m_box)
			{
				vec = (tr - tr2);
			}
			else
			{
				vec = (tr2 - tr);
			}
			
			int index = k->GetShape().GetIndexNormales(*n);
			auto& temp_norm = k->GetShape().GetNormales();
			maths::TVecteur2<float>* true_res = nullptr;
			if (vec.DotProduct(*n) < 0.0f)
			{
				true_res = &temp_norm[(index + 2) % temp_norm.size()];
			}
			else
			{
				true_res = n;
			}
			
			float val = std::min(m_max, t_max) - std::max(m_min, t_min);
			if (val < res.depth)
			{
				res.reference = k;
				res.depth = val;
				if (k != m_box) 
				{
					res.incident = m_box;
				}
				else 
				{
					res.incident = t_box;
				}
				res.normal_collide = true_res;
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

void ez::physics::PhysicsManager::ResolveCollision(float dt)
{
	maths::TVecteur2<float>* normal = nullptr;
	float dot = std::numeric_limits<float>::max();
	auto& test = data.incident->GetShape().GetVertices();
	for (auto& norm : data.incident->GetShape().GetNormales())
	{
		auto temp = data.normal_collide->DotProduct(norm);
		if (temp < dot)
		{
			dot = temp;
			normal = &norm;
		}
	}
	
	if (!normal)
	{
		return;
	}
	
	// Index point using normal
	int r_index = data.reference->GetShape().GetIndexNormales(*data.normal_collide);
	int i_index = data.incident->GetShape().GetIndexNormales(*normal);
	
	// Point ref
	auto r_a = data.reference->GetShape().GetVertices()[r_index];
	auto r_b = data.reference->GetShape().GetVertices()[(r_index + 1) % data.reference->GetShape().GetVertices().size()];
	
	// Point inc
	auto i_a = data.incident->GetShape().GetVertices()[i_index];
	auto i_b = data.incident->GetShape().GetVertices()[(i_index + 1) % data.incident->GetShape().GetVertices().size()];
	
	// Draw resquest
	// DrawRequest::AddRequest(3.f, i_a,i_b);
	// DrawRequest::AddRequest(3.f, r_a,r_b);
	
	// Normal wall
	auto norm_wall1 = (r_a - r_b).Normalize();
	auto norm_wall2 = (r_b - r_a).Normalize();
	
	// Wall 1 
	auto vec_1_wall1 = (i_a - r_a);
	auto vec_2_wall1 = (i_b - r_a);
	
	// Positif, à droite du wall1
	float dot1_wall1 = vec_1_wall1.DotProduct(norm_wall1);
	float dot2_wall1 = vec_2_wall1.DotProduct(norm_wall1);
	
	float t = dot1_wall1 / (dot1_wall1 - dot2_wall1);
	
	// Wall 2
	auto vec_1_wall2 = (i_a - r_b);
	auto vec_2_wall2 = (i_b - r_b);
	
	// Positif, à droite du wall1
	float dot1_wall2 = vec_1_wall2.DotProduct(norm_wall2);
	float dot2_wall2 = vec_2_wall2.DotProduct(norm_wall2);
	
	float t2 = dot1_wall2 / (dot1_wall2 - dot2_wall2);
	
	maths::TVecteur2<float> ClippedVertices[2] = {i_a, i_b};
	
	if (dot1_wall1 > 0.0f && dot2_wall1 > 0.0f && dot1_wall2 > 0.0f && dot2_wall2 > 0.0f)
	{
		return;
	}
	
	if (dot1_wall1 > 0.0f)
	{
		ClippedVertices[0] = i_a + t * (i_b - i_a);
	}
	
	if (dot2_wall1 > 0.0f)
	{
		ClippedVertices[1] = i_a + t * (i_b - i_a);
	}
	
	if (dot1_wall2 > 0.0f)
	{
		ClippedVertices[0] = i_a + t2 * (i_b - i_a);
	}
	if (dot2_wall2 > 0.0f)
	{
		ClippedVertices[1] = i_a + t2 * (i_b - i_a);
	}
	
	std::vector<maths::TVecteur2<float>> contacts_points;
	maths::TVecteur2<float> tab[2] = {ClippedVertices[0].Norm() > 0 ? ClippedVertices[0] : i_a,ClippedVertices[1].Norm() > 0 ? ClippedVertices[1] : i_b};
	for (auto& p : tab)
	{
		auto c = p - r_b;
		float val = data.normal_collide->DotProduct(c);
		if (val < 0.0f){
			contacts_points.push_back(p);
		}
	}
	
	// Impulse
	auto ref = data.reference;
	auto inci = data.incident;
	
	//std::cout << "Current collide : " << ref->GetOwner()->GetName() << " (ref) avec " << inci->GetOwner()->GetName() << "(inci)" << std::endl;
	
	float rinvmass = 1.f / ref->Mass;
	float iinvmass = 1.f / inci->Mass;
	
	float rinviner = 1.f / ref->Inerties;
	float iinviner = 1.f / inci->Inerties;
	
	if (ref->isStatic || ref->Mass == 0.0f)
	{
		rinvmass = 0.0f;
		rinviner = 0.0f;
	}
	
	if (inci->isStatic || inci->Mass == 0.0f)
	{
		iinvmass = 0.0f;
		iinviner = 0.0f;
	}
	
	std::cout << "contacts: " << contacts_points.size()
		  << " depth: " << data.depth
		  << " n: (" << data.normal_collide->x << "," << data.normal_collide->y << ")"
		  << std::endl;

	for (auto& c : contacts_points)
	{
		maths::TVecteur2<float> rvec = (c - (ref->GetOwner()->GetTransform().m_position + ref->GetTransform().m_position));
		maths::TVecteur2<float> ivec = (c - (inci->GetOwner()->GetTransform().m_position + inci->GetTransform().m_position));
		auto n = data.normal_collide;
		float e = std::max(inci->Restitution, ref->Restitution);
		
		maths::TVecteur2<float> ivecrot = ivec;
		maths::TVecteur2<float> rvecrot = rvec;
		
		maths::TVecteur2<float> vrel = ((inci->LineareVelocity + inci->AngularVelocity * ivecrot.Rotate(90.f)) - (ref->LineareVelocity + ref->AngularVelocity * rvecrot.Rotate(90.f)));
		
		float vn = vrel.DotProduct(*n);
		
		if (vrel.DotProduct(*n) > 0)
		{
			continue;
		}
		
		float K = rinvmass + iinvmass + std::pow(rvec.CrossProduct(*n),2) * rinviner + std::pow(ivec.CrossProduct(*n),2) * iinviner;
		if (K <= EPSILON)
		{
			return;
		}
		
		std::cout << "  vrel.n: " << vn << " e: " << e << " K: " << K << std::endl;
		if (vn > 0) { std::cout << "  -> skip (separating)" << std::endl; continue; }
		
		float j = -(1.f + e) *  (vrel.DotProduct(*n)) / K;
		
		//j /= contacts_points.size();
		
		ref->LineareVelocity -= j * rinvmass * *n;
		ref->AngularVelocity -= j * (rvec.CrossProduct(*n)) * rinviner;
		
		inci->LineareVelocity += j * iinvmass * *n;
		inci->AngularVelocity += j * (ivec.CrossProduct(*n)) * iinviner;
	}
	
	auto toto = *(data.normal_collide) * data.depth * rinvmass / (rinvmass + iinvmass);
	auto tata = *(data.normal_collide) * data.depth * iinvmass / (rinvmass + iinvmass);
	
	ref->GetOwner()->GetTransform().m_position -= toto;
	inci->GetOwner()->GetTransform().m_position += tata;
}

void ez::physics::PhysicsManager::Gravity(float dt, GameObject& obj)
{
	if (gravity)
	{
		auto rig = obj.GetComponent<ez::components::physics::Rigidbody2D>();
		if (rig && !rig->isStatic)
		{
			rig->LineareVelocity += m_gravity * dt;
			//rig->GetOwner()->GetTransform().m_position += rig->LineareVelocity * dt; 
		}	
	}
}