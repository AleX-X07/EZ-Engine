#pragma once

#include <maths/vecteur/vecteur2d.h>
#include <maths/vecteur/vecteur3d.h>
#include <maths/matrix/matrix.h>

namespace ez::data
{
	struct Transform
	{
	};

	struct Transform2D final : public Transform
	{
		maths::TVecteur2<float> m_position = { 0.0f,0.0f };
		float m_rotation = 0.0f;
		maths::TVecteur2<float> m_scale = { 1.0f,1.0f };

		Transform2D operator+(const Transform2D& other);
		Transform2D& operator+=(const Transform2D& other);
		
		void Rotate(float angle);
		void SetRotation(float angle);
	};

	struct Transform3D final : public Transform
	{
		maths::TVecteur3<float> m_position = { 0.0f,0.0f,0.0f };
		maths::TMatrix<float, 3, 3> m_orientation = maths::TMatrix<float, 3, 3>::Identity();
		maths::TVecteur3<float> m_scale = { 1.0f,1.0f,1.0f };

		// Need 3d
	/*	void Rotate(float angle)
		{
			auto rad = maths::DegreeToRad(angle);
			maths::TMatrix<float, 2, 2> rotate2d =
			{
				{ std::cos(rad), -std::sin(rad) },
				{ std::sin(rad), std::cos(rad) }
			};
			auto new_orientation = rotate2d * m_orientation;
			m_orientation = new_orientation;
		};

		void SetRotation(float angle)
		{
			auto rad = maths::DegreeToRad(angle);
			m_orientation =
			{
				{ std::cos(rad), -std::sin(rad) },
				{ std::sin(rad), std::cos(rad) }
			};
		}*/
	};
}