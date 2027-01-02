#pragma once

#include "Scene.h"
#include "SceneManager.h"
#include "Button.h"
#include "TextObject.h"

class MainMenu : public Scene
{
	public:

	MainMenu() = default;
	void OnEnter() override
	{
		Button* button = new Button([]()
			{
				SM.SetNextScene("GameSelector");
			});
		button->GetTransform()->position = { 680.f, 390.f };
		button->GetTransform()->scale = { 1.3f, 0.3f };

		_ui.push_back(button);

		TextObject* title = new TextObject("TRIA UN MINIJOC");
		title->GetTransform()->position = { 680.f, 170.f };
		title->GetTransform()->scale = { 1.5f, 1.5f };
		_ui.push_back(title);

		TextObject* buttonLabel = new TextObject("OBRIR MENU");
		buttonLabel->GetTransform()->position = { 680.f, 390.f };
		buttonLabel->GetTransform()->scale = { 1.f, 1.f };
		_ui.push_back(buttonLabel);
	}

	void OnExit() override
	{
		Scene::OnExit();
	}

	void Update() override
	{
		Scene::Update();
	}

	void Render() override
	{
		Scene::Render();
	}
};