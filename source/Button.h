#pragma once
#include <functional>
#include "ImageObject.h"
#include "InputManager.h"

class Button : public ImageObject
{
	public:
		typedef std::function<void()> OnClickLambda;

		Button(OnClickLambda onclick) : ImageObject("resources/xd.png", Vector2(0.f, 0.f), Vector2(206.f, 562.f))
		{
			_onClick = onclick;

			//Test-  Eliminar després

			_transform->position = Vector2(300.f, 300.f);
			_transform->scale = Vector2(1.f, 1.f);

			_physics->Init(_transform, b2_staticBody);
		}

		virtual void Update() override
		{
			if (!_isHovered && _physics->CheckCollisionWithPoint({IM->GetMouseX(), IM->GetMouseY()}))
			{
				OnHoverEnter();
			}

			else if (_isHovered && !_physics->CheckCollisionWithPoint({ IM->GetMouseX(), IM->GetMouseY() }))
			{
				OnHoverExit();
			}

			else if (_isHovered && IM->GetLeftClick())
			{
				OnClicked();
			}

			Object::Update();
				
		}

		virtual void Render() override
		{
			Object::Render();
		}

	private:
		bool _isHovered = false;
		OnClickLambda _onClick;

		void OnHoverEnter()
		{
			_physics->AlignToAngle(90.f);
			_isHovered = true;
		}

		void OnHoverExit()
		{
			_physics->AlignToAngle(0.f);
			_isHovered = false;
		}

		void OnClicked()
		{
			_onClick();
		}
};