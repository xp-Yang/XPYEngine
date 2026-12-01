#ifndef TransformComponent_hpp
#define TransformComponent_hpp

#include "Logical/Framework/Component/Component.hpp"

struct TransformComponent : public Component {
	TransformComponent(GObject* parent) : Component(parent) {}

	Vec3 translation = { 0.0f, 0.0f, 0.0f };
	Vec3 rotation = { 0.0f, 0.0f, 0.0f };
	Vec3 scale = { 1.0f, 1.0f, 1.0f };

	Mat4 transform() const
	{
		return Math::composeMatrix(scale, rotation, translation);
	}
};

#endif // !TransformComponent_hpp
