class CfgPatches
{
	class NamalskBlizzardHearing
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts", "namalsk_survival"};
	};
};

class CfgMods
{
	class NamalskBlizzardHearing
	{
		type = "mod";
		dependencies[] = {"Game", "World"};

		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"NamalskBlizzardHearing/scripts/4_World"};
			};
		};
	};
};
