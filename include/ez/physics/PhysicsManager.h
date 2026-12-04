#pragma once

#include <ez/GameScene.h>
#include <ez/components/physics/2D/BoxCollider2D.h>

#include <systeme/Systeme.h>

#include <unordered_map>

namespace ez::physics
{
	struct CollideData
	{
		ez::components::physics::BoxCollider2D* target = nullptr;
		maths::TVecteur2<float>* normal_collide;
		float depth = 0.0f;
	};

	class PhysicsManager
	{
	private:
		ez::GameScene* m_scene = nullptr;

		std::vector<ez::GameObject*> m_collider;

		CollideData data;

	public:
		PhysicsManager() = default;
		~PhysicsManager() = default;
	
		void SetScene(ez::GameScene* scene);
		
		void Update(float dt, systeme::Systeme& m_systeme);

	private:
		void SetObjectWithCollider();
		maths::TVecteur2<float> MaxPoint(std::vector<maths::TVecteur2<float>>& tab);
		maths::TVecteur2<float> MinPoint(std::vector<maths::TVecteur2<float>>& tab);

		// Check collisions
		bool SeparatedAxisTheorem(GameObject& obj, GameObject& other, CollideData& res);

		bool CheckCollisionAABB(GameObject& obj, GameObject& other);
		bool CheckCollisionOBB(GameObject& obj, GameObject& other);

		// Resolve collisions
		void ResolveCollision(GameObject& obj, GameObject& other);
	};
}