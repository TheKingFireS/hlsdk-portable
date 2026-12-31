// mp3 support added by Killar
// Ported to engine music streaming (pfnPrimeMusicStream / S_FadeMusicVolume).

#include "hud.h"
#include "cl_util.h"
#include "mp3.h"
#include "render_api.h"

#include <string.h>

// Defined in glmanager.cpp; declared here to avoid pulling in GL headers.
extern render_api_t gRenderfuncs;

// Warn once per missing function so the console isn't flooded every frame.
static bool s_warnedNoFade = false;
static bool s_warnedNoPrime = false;
static bool s_warnedNoVolumeCvar = false;

static void WarnOnce(bool& flag, const char* msg)
{
	if (flag)
		return;

	flag = true;

	if (gEngfuncs.pfnConsolePrint)
		gEngfuncs.pfnConsolePrint(msg);
}

// Safe wrapper around S_FadeMusicVolume.
static void SafeFadeMusicVolume(float percent)
{
	if (gRenderfuncs.S_FadeMusicVolume)
	{
		gRenderfuncs.S_FadeMusicVolume(percent);
		return;
	}

	WarnOnce(s_warnedNoFade, "mp3: gRenderfuncs.S_FadeMusicVolume is NULL\n");
}

// Safe wrapper around pfnPrimeMusicStream.
static void SafePrimeMusicStream(const char* pszSong, int loop)
{
	if (gEngfuncs.pfnPrimeMusicStream)
	{
		gEngfuncs.pfnPrimeMusicStream(pszSong, loop);
		return;
	}

	WarnOnce(s_warnedNoPrime, "mp3: gEngfuncs.pfnPrimeMusicStream is NULL\n");
}

// Returns the cvar value, or a sane default if the cvar wasn't created.
static float GetVolumeValue(cvar_t* cv)
{
	if (cv)
		return cv->value;

	WarnOnce(s_warnedNoVolumeCvar, "mp3: fmod_volume cvar is NULL, defaulting to 1.0\n");
	return 1.0f;
}

int CMP3::Initialize()
{
	m_flFadeoutStart = 0;
	m_flFadeoutDuration = 0;
	m_iIsPlaying = 0;
	m_szMP3File[0] = 0;

	// Volume of the streamed music track (0.0 - 1.0).
	m_pVolume = CVAR_CREATE("fmod_volume", "1.0", FCVAR_ARCHIVE);

	if (!m_pVolume)
		WarnOnce(s_warnedNoVolumeCvar, "mp3: CVAR_CREATE(fmod_volume) returned NULL\n");

	return 1;
}

int CMP3::Shutdown()
{
	if (m_iIsPlaying)
		StopMP3(0);

	return 1;
}

int CMP3::StopMP3(float fade)
{
	if (fade == 0)
	{
		SafePrimeMusicStream(NULL, 0);
		m_iIsPlaying = 0;
		m_flFadeoutStart = 0;
		m_flFadeoutDuration = 0;
		return 1;
	}

	m_flFadeoutStart = gEngfuncs.GetClientTime();
	m_flFadeoutDuration = fade;

	return 1;
}

int CMP3::PlayMP3(const char* pszSong)
{
	if (!pszSong)
		return 0;

	m_flFadeoutStart = 0;
	m_flFadeoutDuration = 0;

	SafeFadeMusicVolume((1.0f - GetVolumeValue(m_pVolume)) * 100.0f);

	if (m_iIsPlaying)
	{
		if (!strcmp(m_szMP3File, pszSong))
		{
			// buz: we are playing this song now, dont do anything
			return 1;
		}
		// don't do anything, PrimeMusicStream will clear out the stream
	}

	SafePrimeMusicStream(pszSong, 0);
	m_iIsPlaying = 1;
	strncpy(m_szMP3File, pszSong, sizeof(m_szMP3File) - 1);
	m_szMP3File[sizeof(m_szMP3File) - 1] = 0;

	return 1;
}

// buz - smooth fadeout of the music
void CMP3::Frame()
{
	float volumeValue = GetVolumeValue(m_pVolume);

	if (m_flFadeoutDuration)
	{
		float delta = (gEngfuncs.GetClientTime() - m_flFadeoutStart) / m_flFadeoutDuration;
		if (delta > 1)
		{
			// fadeout finished, turn off
			StopMP3(0);
			return;
		}

		// Wargon: fade starts from the current volume.
		float volume = volumeValue * (1.0f - delta);
		SafeFadeMusicVolume((1.0f - volume) * 100.0f);
	}
	else
	{
		// Wargon: real-time volume adjustment.
		SafeFadeMusicVolume((1.0f - volumeValue) * 100.0f);
	}
}