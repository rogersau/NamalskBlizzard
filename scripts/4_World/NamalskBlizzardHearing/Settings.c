class NBHSettings
{
	static const int CURRENT_VERSION = 1;
	static const string DIRECTORY = "$profile:NamalskBlizzardHearing";
	static const string PATH = DIRECTORY + "\\Settings.json";

	int ConfigVersion = CURRENT_VERSION;
	float CacheIntervalSeconds = 1.0;
	float BuildupEndMultiplier = 0.35;
	float PeakMultiplier = 0.0;
	float PeakFadeSeconds = 60.0;
	bool RespectNamalskNightSensoryPolicy = true;
	bool DebugLogging = false;

	protected static ref NBHSettings s_Instance;

	static NBHSettings Get()
	{
		if (!s_Instance)
			Load();

		return s_Instance;
	}

	protected static void Load()
	{
		s_Instance = new NBHSettings();
		string errorMessage;

		if (FileExist(PATH))
		{
			NBHSettings loaded;
			if (JsonFileLoader<NBHSettings>.LoadFile(PATH, loaded, errorMessage) && loaded)
				s_Instance = loaded;
			else
				ErrorEx("[NamalskBlizzardHearing] Could not load settings: " + errorMessage);
		}
		else
		{
			MakeDirectory(DIRECTORY);
			JsonFileLoader<NBHSettings>.SaveFile(PATH, s_Instance, errorMessage);
			if (errorMessage != string.Empty)
				ErrorEx("[NamalskBlizzardHearing] Could not save default settings: " + errorMessage);
		}

		s_Instance.Validate();
	}

	protected void Validate()
	{
		ConfigVersion = CURRENT_VERSION;
		CacheIntervalSeconds = Math.Clamp(CacheIntervalSeconds, 0.1, 10.0);
		BuildupEndMultiplier = Math.Clamp(BuildupEndMultiplier, 0.0, 1.0);
		PeakMultiplier = Math.Clamp(PeakMultiplier, 0.0, 1.0);
		PeakFadeSeconds = Math.Max(PeakFadeSeconds, 1.0);
	}
};
