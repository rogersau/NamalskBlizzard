/**
 * Applies a cached, configurable multiplier to ordinary AI noise while
 * Namalsk's Blizzard event is active. Gunshots and explosive/projectile noise
 * use separate engine paths and retain their normal strength.
 */
modded class NoiseAIEvaluate
{
	static override float GetNoiseReduction(Weather weather)
	{
		return super.GetNoiseReduction(weather) * NBHBlizzardHearing.GetMultiplier();
	}
};

class NBHBlizzardHearing
{
	protected static bool s_Initialized;
	protected static float s_CachedMultiplier = 1.0;
	protected static int s_NextUpdateTime;
	protected static int s_LastPhase = -2;

	static float GetMultiplier()
	{
		int now = GetGame().GetTime();
		if (!s_Initialized || now >= s_NextUpdateTime)
			Update(now);

		return s_CachedMultiplier;
	}

	protected static void Update(int now)
	{
		NBHSettings settings = NBHSettings.Get();
		s_Initialized = true;
		s_NextUpdateTime = now + Math.Round(settings.CacheIntervalSeconds * 1000.0);
		s_CachedMultiplier = 1.0;

		Blizzard storm = GetActiveBlizzard();
		if (!storm)
		{
			LogPhaseChange(-1, settings);
			return;
		}

		int phase = storm.GetActivePhaseID();
		float phaseRemaining = Math.Clamp(storm.GetCurrentPhaseTimeRemainingNormalized(), 0.0, 1.0);
		float phaseProgress = 1.0 - phaseRemaining;

		switch (phase)
		{
			case NamEventPhase.INIT:
				s_CachedMultiplier = Lerp(1.0, settings.BuildupEndMultiplier, phaseProgress);
				break;

			case NamEventPhase.MID:
				float midElapsed = storm.GetCurrentPhaseLength() - storm.GetCurrentPhaseTimeRemaining();
				float peakProgress = Math.Clamp(midElapsed / settings.PeakFadeSeconds, 0.0, 1.0);
				s_CachedMultiplier = Lerp(settings.BuildupEndMultiplier, settings.PeakMultiplier, peakProgress);
				break;

			case NamEventPhase.END:
				s_CachedMultiplier = Lerp(settings.PeakMultiplier, 1.0, phaseProgress);
				break;
		}

		if (settings.RespectNamalskNightSensoryPolicy)
			s_CachedMultiplier = ApplyOptionalNamalskNightPolicy(storm, s_CachedMultiplier);

		s_CachedMultiplier = Math.Clamp(s_CachedMultiplier, 0.0, 1.0);
		LogPhaseChange(phase, settings);
	}

	protected static float ApplyOptionalNamalskNightPolicy(Blizzard storm, float stormMultiplier)
	{
		// Optional reflection keeps NamalskNight from becoming a hard dependency.
		// 0 = retain Blizzard suppression, 1 = release all suppression.
		float sensoryRelease;
		if (g_Script.CallFunction(storm, "NamalskNightGetInfectedSenseRelease", sensoryRelease, null))
			return Lerp(stormMultiplier, 1.0, Math.Clamp(sensoryRelease, 0.0, 1.0));

		return stormMultiplier;
	}

	protected static Blizzard GetActiveBlizzard()
	{
		NamEventManager manager = NamEventManager.GetInstance();
		if (!manager || !manager.IsEventActive(Blizzard))
			return null;

		return Blizzard.Cast(manager.GetEvent(Blizzard));
	}

	protected static float Lerp(float from, float to, float progress)
	{
		return from + ((to - from) * progress);
	}

	protected static void LogPhaseChange(int phase, NBHSettings settings)
	{
		if (!settings.DebugLogging || phase == s_LastPhase)
			return;

		s_LastPhase = phase;
		PrintFormat("[NamalskBlizzardHearing] Phase %1, ordinary-noise multiplier %2", phase, s_CachedMultiplier);
	}
};
