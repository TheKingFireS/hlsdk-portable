// mp3 support added by Killar
// Ported to engine music streaming (pfnPrimeMusicStream / S_FadeMusicVolume).

#ifndef MP3_H
#define MP3_H

class CMP3
{
private:
	int		m_iIsPlaying;

	// buz: mp3 file name:
	char	m_szMP3File[128];
	// buz: for fadeout:
	float	m_flFadeoutStart;
	float	m_flFadeoutDuration;

	cvar_t *m_pVolume;

public:
	int		Initialize();
	int		Shutdown();
	int		PlayMP3( const char *pszSong );
	int		StopMP3( float fade );
	void	Frame();
};

extern CMP3 gMP3;
#endif
