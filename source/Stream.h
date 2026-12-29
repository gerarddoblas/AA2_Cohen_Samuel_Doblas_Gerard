#pragma once
#include <SDL3/SDL_audio.h>
#include <vector>
#include <iostream>

//Estructura per desar les dades d'un .wav
struct SoundData
{
	Uint8* wavData;				//Dades (= contingut) de l'àudio (bytes)
	Uint32 wavDataLength;	//Llargada de les dades (núm. bytes)
	SDL_AudioSpec spec;		//Format de l'àudio
};

//Estat d'un stream: READY (a punt per reproduir-se), PLAYING (reproduint-se) o STOPPED (parat).
enum StreamState
{
	READY = 1, PLAYING = 2, STOPPED = 3
};

//Estructura que conté un stream (SDL_AudioStream*) i el seu estat (StreamState). Proporciona funcions per reproduir àudio a través d'un SDL_AudioStream*.
class Stream
{
private:
	SDL_AudioStream* _stream;
	StreamState _state;

public:
	/// <summary>
	/// Crea un stream d'àudio amb un determinat format, el vincula a un dispositiu d'àudio i posa el seu estat a READY.
	/// Aquest constructor NO ha de ser cridat per l'usuari. L'AudioManager s'encarrega de construir streams quan és pertinent.
	/// </summary>
	/// <param name="soundSpec">El format font del stream (ha de correspondre's amb el del .wav a què estarà vinculat).</param>
	/// <param name="deviceId">L'id del dispositiu d'àudio pel qual sonarà el stream.</param>
	Stream(SDL_AudioSpec soundSpec, SDL_AudioDeviceID deviceId)
	{
		//1) Crear un stream d'àudio i:
			//- Utilitzar com a format source el mateix que el del .wav
			//- Deixar el format destí a NULL (canviarà al desitjat pel hardware en ser bindejat)
		_stream = SDL_CreateAudioStream(&soundSpec, NULL);

		//2) Bind (vincular) el stream al dispositiu d'àudio pel qual es desitja que soni
		SDL_BindAudioStream(deviceId, _stream);

		//3) Indicar estat actual
		_state = READY;
	}
	~Stream() {}

	/// <summary>
	/// Funció que va alimentant un stream amb dades per reproduir un so determinat, una única vegada.
	/// NO ha de ser cridada per l'usuari. Cal cridar el seu equivalent a l'AudioManager.
	/// </summary>
	/// <param name="soundData">Les dades (de tipus SoundData*) del clip o cançó que es vol fer sonar</param>
	/// <param name="haltRequest">Variable que controla si cal terminar de cop l'àudio (=/= fer mute).</param>
	void CheckPlayback(SoundData* soundData, std::atomic<bool>& haltRequest)
	{
		while (_state != STOPPED)
		{
			//Si ja s'ha reproduït un cop el stream i la reproducció ha acabat
			//O si cal parar el thread
			if ((_state != READY && SDL_GetAudioStreamQueued(_stream) == 0) || haltRequest)
			{
				StopStream();
			}
			//Si el stream encara no s'ha reproduït i està preparat per fer-ho
			if (_state == READY)
			{
				Uint32 bytesQueued = SDL_GetAudioStreamQueued(_stream);
				int bytesRemaining = ((int)soundData->wavDataLength) - bytesQueued;

				//"Triquinyuela" per variable-length arrays
				std::vector<Uint8> wavDataRemainingVec = std::vector<Uint8>(bytesRemaining, '\0');
				Uint8* wavDataRemaining = &wavDataRemainingVec[0];

				//Copiar memòria: dst, src, len
				SDL_memcpy(wavDataRemaining, (const Uint32*)&soundData->wavData[bytesQueued], bytesRemaining);
				SDL_PutAudioStreamData(_stream, wavDataRemaining, bytesRemaining);

				//Indicar que no es desitja afegir res més al stream fins que no acabi
				SDL_FlushAudioStream(_stream);

				//Evitar que a la següent iteració es repeteixi el so
				_state = PLAYING;
			}
		}
	}

	/// <summary>
	/// Funció que va alimentant un stream amb dades per reproduir un so determinat en bucle.
	/// NO ha de ser cridada per l'usuari. Cal cridar el seu equivalent a l'AudioManager.
	/// </summary>
	/// <param name="soundData">Les dades (de tipus SoundData*) del clip o cançó que es vol fer sonar.</param>
	/// <param name="haltRequest">Variable que controla si cal terminar de cop l'àudio (=/= fer mute).</param>
	void CheckPlaybackLooping(SoundData* soundData, std::atomic<bool>& haltRequest)
	{
		while (_state != STOPPED)
		{
			//Si cal parar el thread
			if (haltRequest)
			{
				StopStream();
			}
			//Si el stream encara no s'ha reproduït i està preparat per fer-ho
			if (_state == READY)
			{
				Uint32 bytesQueued = SDL_GetAudioStreamQueued(_stream);
				int bytesRemaining = ((int)soundData->wavDataLength) - bytesQueued;

				//"Triquinyuela" per variable-length arrays
				std::vector<Uint8> wavDataRemainingVec = std::vector<Uint8>(bytesRemaining, '\0');
				Uint8* wavDataRemaining = &wavDataRemainingVec[0];

				//Copiar memòria: dst, src, len
				SDL_memcpy(wavDataRemaining, (const Uint32*)&soundData->wavData[bytesQueued], bytesRemaining);
				SDL_PutAudioStreamData(_stream, wavDataRemaining, bytesRemaining);

				//Indicar que no es desitja afegir res més al stream fins que no acabi
				SDL_FlushAudioStream(_stream);

				//Evitar que a la següent iteració es repeteixi el so
				_state = PLAYING;
			}
			//Si s'ha acabat el so i cal un nou cicle de reproducció
			if (_state != READY && _state != STOPPED && SDL_GetAudioStreamQueued(_stream) == 0)
			{
				SDL_ClearAudioStream(_stream);
				_state = READY;
			}
		}
	}
	/// <summary>
	/// Funció per parar un stream d'àudio.
	/// NO ha de ser cridada per l'usuari, la classe Stream ja s'encarrega de parar l'àudio quan:
	/// a) No hi ha més dades al stream (= s'ha acabat el clip o la cançó)
	/// b) Ha arribat una sol·licitud de parar el stream (= es vol parar el clip o la cançó abans que acabi).
	/// La funció neteja, fa unbind i destrueix el SDL_AudioStream. Després, actualitza el seu estat a STOPPED.
	/// </summary>
	void StopStream()
	{
		//1) Neteja el SDL_AudioStream
		SDL_ClearAudioStream(_stream);

		//2) Fes unbind del SDL_AudioStream
		SDL_UnbindAudioStream(_stream);

		//3) Destrueix el SDL_AudioStream
		SDL_DestroyAudioStream(_stream);

		//4) Actualitza estat
		_state = STOPPED;
	}

};
