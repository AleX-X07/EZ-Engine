#pragma once

#include <maths/maths.h>

namespace data
{
	struct Transform
	{
	};

	struct Transform2D final : public Transform
	{
		maths::TVecteur2<float> m_position = { 0.0f,0.0f };
		maths::TMatrix<float, 2, 2> m_orientation = maths::TMatrix<float, 2, 2>::Identity();
		maths::TVecteur2<float> m_scale = { 1.0f,1.0f };
	};

	struct Transform3D final : public Transform
	{
		maths::TVecteur3<float> m_position = { 0.0f,0.0f,0.0f };
		maths::TMatrix<float, 3, 3> m_orientation = maths::TMatrix<float, 3, 3>::Identity();
		maths::TVecteur3<float> m_scale = { 1.0f,1.0f,1.0f };
	};
}