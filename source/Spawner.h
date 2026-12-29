#pragma once
#include "Object.h"
#include <queue>

#define SPAWNER Spawner::GetInstance()
class Spawner
{
	private:

		std::queue<Object*> _spawnedObjects;

		Spawner() = default;
		Spawner(Spawner&)= delete;
		Spawner& operator=(const Spawner&) = delete;

	public:
		static Spawner& GetInstance()
		{
			static Spawner instance;
			return instance;
		}

		void SpawnObject(Object* obj)
		{
			_spawnedObjects.push(obj);
		}

		Object* GetSpawnedObjects()
		{
			if (_spawnedObjects.empty())
				return nullptr;

			Object* o = _spawnedObjects.front();
			_spawnedObjects.pop();
			return o;
		}

		int GetSpawnedObjectsCount()
		{
			return _spawnedObjects.size();
		}

		void ClearSpawnedObjects()
		{
			while (!_spawnedObjects.empty())
			{
				delete _spawnedObjects.front();
				_spawnedObjects.pop();
			}
		}
};