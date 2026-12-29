#pragma once
#include "Transform.h"
#include "Renderer.h"
#include "RigidBody.h"

class Object
{
private:
	bool _isPendingDestroy = false;

protected:
	Renderer* _renderer = nullptr;
	Transform* _transform;
	RigidBody* _physics = nullptr;

public:
	Object()
	{
		_transform = new Transform();
		_physics = new RigidBody();
	}
	~Object()
	{
		delete _transform;
		_transform = nullptr;

		delete _renderer;
		_renderer = nullptr;

		delete _physics;
		_physics = nullptr;
	}
	virtual void Update()
	{
		if (_physics)
			_physics->Update();

		_renderer->Update(0.02f);	//50FPS
	}

	virtual void Render()
	{
		_renderer->Render();
	}

	Transform* GetTransform() { return _transform; }
	RigidBody* GetRigidBody() { return _physics; }

	//De moment no fan res
	bool IsPendingDestroy() const { return _isPendingDestroy; }
	virtual void Destroy() { _isPendingDestroy = true; }
};