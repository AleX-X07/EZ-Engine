#pragma once

#include <maths/vecteur/vecteur2d.h>
#include <maths/vecteur/vecteur3d.h>
#include <maths/matrix/matrix.h>

namespace data
{
	struct Transform
	{
	};

	struct Transform2D final : public Transform
	{
		maths::TVecteur2<float> m_position = { 0.0f,0.0f };
		float m_rotation = 0.0f;
		maths::TVecteur2<float> m_scale = { 1.0f,1.0f };

		void Rotate(float angle)
		{
			m_rotation += angle;
		}

		void SetRotation(float angle)
		{
			m_rotation = angle;
		}

		Transform2D operator+(const Transform2D& other)
		{
			Transform2D tr;
			tr.m_position = m_position + other.m_position;
			tr.m_rotation = m_rotation + other.m_rotation;
			tr.m_scale = { m_scale.x * other.m_scale.x, m_scale.y * other.m_scale.y };
			return tr;
		}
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