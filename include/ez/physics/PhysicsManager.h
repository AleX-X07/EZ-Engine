#pragma once

#include <limits>

#include <maths/maths.h>

#include <ez/GameScene.h>
#include <ez/components/physics/2D/BoxCollider2D.h>

#include <systeme/Systeme.h>


namespace ez::physics
{
	struct CollideData
	{
		ez::components::physics::BoxCollider2D* reference = nullptr;
		ez::components::physics::BoxCollider2D* incident = nullptr;
		maths::TVecteur2<float>* normal_collide = nullptr;
		float depth = std::numeric_limits<float>::max();
		void Reset()
		{
			reference = nullptr;
			incident = nullptr;
			normal_collide = nullptr;
			depth = std::numeric_limits<float>::max();
		}
	};

	class PhysicsManager
	{
	private:
		maths::TVecteur2<float> m_gravity = {0.0f, 9.80665f};
		
		ez::GameScene* m_scene = nullptr;

		std::vector<ez::GameObject*> m_collider;
		
		CollideData data;
		
		bool gravity = false;

	public:
		PhysicsManager() = default;
		~PhysicsManager() = default;
	
		void SetScene(ez::GameScene* scene);
		
		void Update(float dt, systeme::Systeme& m_systeme);
		void Imgui();
		
	private:
		void SetObjectWithCollider();
		maths::TVecteur2<float> MaxPoint(std::vector<maths::TVecteur2<float>>& tab);
		maths::TVecteur2<float> MinPoint(std::vector<maths::TVecteur2<float>>& tab);

		// Check collisions
		bool SeparatedAxisTheorem(GameObject& obj, GameObject& other, CollideData& res);

		bool CheckCollisionAABB(GameObject& obj, GameObject& other);
		bool CheckCollisionOBB(GameObject& obj, GameObject& other);

		// Resolve collisions
		void Clipping(maths::TVecteur2<float> (&ClippedVertices)[2], 
			maths::TVecteur2<float>& r_a, maths::TVecteur2<float>& r_b, 
			maths::TVecteur2<float>& i_a, maths::TVecteur2<float>& i_b);
		void Impulse(std::vector<maths::TVecteur2<float>>& contact_points);
		void ResolveCollision();
		
		// Physique
		void Gravity(float dt, GameObject& obj);
	};
}