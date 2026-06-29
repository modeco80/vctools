#include <core/hashtoname_table.hpp>
#include "core/hashtoname.hpp"

namespace vc::archive::lastgen {
		class Nhl2k8Ps2Bruteforce : public HashBruteforce {
		std::optional<std::string> tryBruteforce(u32 hash) override {
#define tryNameIntSuffix(name, format, end)              \
	for(auto i = 0; i < end; ++i) {                      \
		char iffName[32] {};                             \
		sprintf(&iffName[0], name format ".iff", i + 1); \
		if(vc::crc32StringCase(iffName) == hash) {       \
			return std::string(&iffName[0]);        \
		}                                                \
	}

		tryNameIntSuffix("Schedule", "%d", 998)
		tryNameIntSuffix("goal", "%02d", 98)
		tryNameIntSuffix("floor", "%02d", 98)
		tryNameIntSuffix("coach", "%03d", 998)
		tryNameIntSuffix("ref", "%03d", 998)
		tryNameIntSuffix("players/plyr", "%04d", 9998)
		tryNameIntSuffix("CreateTeamJMB", "%02d", 98)
		tryNameIntSuffix("STAD_CRT", "%02d", 98)
		tryNameIntSuffix("glassBreaking", "%d", 6)

#undef tryNameIntSuffix

			return std::nullopt;
		}
	};

	HashBruteforce* nhlk8_ps2Bruteforce() {
		static Nhl2k8Ps2Bruteforce brute;
		return &brute;
	}

	// This is a game-specific table which provides hash to name mappings for
	// the archive data. This table contains only names which are completely static.
	//
	// The hash lookup function which uses this table also brute-forces keys dynamically at runtime,
	// which takes much less time (since we drastically limit the domain the bruteforce needs)
	BEGIN_HASH_NAME_TABLE(nhl2k8_ps2)
		HASH_NAME("3dOverlays.iff"),
		HASH_NAME("AIAnimData.iff"),
		HASH_NAME("ANM_TableInfo.iff"),
		HASH_NAME("AccuracyDiag.iff"),
		HASH_NAME("AlbumCovers.iff"),
		HASH_NAME("Clip.iff"),
		HASH_NAME("CoachPhotos.iff"),
		HASH_NAME("CoachSuits.iff"),
		HASH_NAME("CountryFlags.iff"),
		HASH_NAME("CreateTeamCameras.iff"),
		HASH_NAME("CrowdAnimDBPOffs.iff"),
		HASH_NAME("CrowdAnimDBReg.iff"),
		HASH_NAME("CrowdAnimDBTStick.iff"),
		HASH_NAME("CutsceneMappingTable.iff"),
		HASH_NAME("CutsceneSetStrings.iff"),
		HASH_NAME("CutsceneSetsData.iff"),
		HASH_NAME("DolbySNEs.iff"),
		HASH_NAME("Frontend.iff"),
		HASH_NAME("GameData.iff"),
		HASH_NAME("Gameplay.iff"),
		HASH_NAME("LightEditor.iff"),
		HASH_NAME("Momentum.iff"),
		HASH_NAME("MusicPlayer.iff"),
		HASH_NAME("NHLTeamRivals.iff"),
		HASH_NAME("PS2Eula_SCEA.iff"),
		HASH_NAME("ParametricPaths.iff"),
		HASH_NAME("PartyModeShell.iff"),
		HASH_NAME("PlayerNames.iff"),
		HASH_NAME("Player_Contracts.iff"),
		HASH_NAME("Portrait.iff"),
		HASH_NAME("PresentationScripts.iff"),
		HASH_NAME("PresetRenders.iff"),
		HASH_NAME("ShellBackgroundScenes.iff"),
		HASH_NAME("ShellBackgroundsData.iff"),
		HASH_NAME("SkyboxBackgrounds.iff"),
		HASH_NAME("SkyboxTrophies.iff"),
		HASH_NAME("SkyboxUnlockables.iff"),
		HASH_NAME("SpecialMoveGfx.iff"),
		HASH_NAME("StrategyInfo.iff"),
		HASH_NAME("TeamLogos.iff"),
		HASH_NAME("TeamSettings.iff"),
		HASH_NAME("Title.iff"),
		HASH_NAME("TournamentTexturres.iff"),
		HASH_NAME("TradingCards.iff"),
		HASH_NAME("Trivia.iff"),
		HASH_NAME("TrophyWinners.iff"),
		HASH_NAME("arenas.iff"),
		HASH_NAME("audio/CrowdAudio.iff"),
		HASH_NAME("audio/HashCrowd.iff"),
		HASH_NAME("audio/HashMusic.iff"),
		HASH_NAME("audio/KAudioSliders.iff"),
		HASH_NAME("audio/MusicAudio.iff"),
		HASH_NAME("audio/director.iff"),
		HASH_NAME("audio/sfx_arena.iff"),
		HASH_NAME("audio/sfx_arena_minigame.iff"),
		HASH_NAME("audio/sfx_arena_pond.iff"),
		HASH_NAME("audio/sfx_glbl.iff"),
		HASH_NAME("fonts.iff"),
		HASH_NAME("global.iff"),
		HASH_NAME("keyboard.iff"),
		HASH_NAME("kush.iff"),
		HASH_NAME("lines.iff"),
		HASH_NAME("lines.iff"),
		HASH_NAME("locations.iff"),
		HASH_NAME("minilogos.iff"),
		HASH_NAME("roster.iff"),
		HASH_NAME("sega.iff"),
		HASH_NAME("states.iff"),
		HASH_NAME("vc.iff"),
		HASH_NAME_AUDIO("chants"),
		HASH_NAME_AUDIO("color_plyrs"),
		HASH_NAME_AUDIO("crowd"),
		HASH_NAME_AUDIO("lines"),
		HASH_NAME_AUDIO("femusic"),
		HASH_NAME_AUDIO("music"),
		HASH_NAME_AUDIO("pa_plyrs"),
		HASH_NAME_AUDIO("playercom"),
		HASH_NAME_AUDIO("playercom2"),
		HASH_NAME_AUDIO("players"),
		HASH_NAME_AUDIO("teams"),
		HASH_NAME_LANGUAGE("AirHockey.iff"),
		HASH_NAME_LANGUAGE("ChallengeDataText.iff"),
		HASH_NAME_LANGUAGE("CommunityChestText.iff"),
		HASH_NAME_LANGUAGE("ContractCoachText.iff"),
		HASH_NAME_LANGUAGE("ContractNegsText.iff"),
		HASH_NAME_LANGUAGE("EmailTemplates.iff"),
		HASH_NAME_LANGUAGE("FranchIncentives.iff"),
		HASH_NAME_LANGUAGE("FranchiseTips.iff"),
		HASH_NAME_LANGUAGE("NHLTrivia.iff"),
		HASH_NAME_LANGUAGE("NewFeatures.iff"),
		HASH_NAME_LANGUAGE("PartyModeStyles.iff"),
		HASH_NAME_LANGUAGE("PartyTextures.iff"),
		HASH_NAME_LANGUAGE("Register.iff"),
		HASH_NAME_LANGUAGE("SHELLGAME.iff"),
		HASH_NAME_LANGUAGE("SHELLGLOBAL.iff"),
		HASH_NAME_LANGUAGE("SHELLSHELL.iff"),
		HASH_NAME_LANGUAGE("Shuffleboard.iff"),
		HASH_NAME_LANGUAGE("Text.iff"),
		HASH_NAME_LANGUAGE("TriviaQuestions.iff"),
		HASH_NAME_LANGUAGE("UniformData.iff"),
		HASH_NAME_LANGUAGE("UnlockableDataText.iff"),
		HASH_NAME_LANGUAGE("battlemode_rules.iff"),
		HASH_NAME_LANGUAGE("credits.iff"),
		HASH_NAME_LANGUAGE("legal.iff"),
		HASH_NAME_LANGUAGE_EXCEPT_ENGLISH("PS2Eula.iff"),
		HASH_NAME_LANGUAGE_SUFFIX("3dOverlays_", ".iff"),
		HASH_NAME_LANGUAGE_SUFFIX("3dOverlays_", ".iff"),
		HASH_NAME_LANGUAGE_SUFFIX("BandBios_", ".iff"),
		HASH_NAME_LANGUAGE_SUFFIX("Dolby_", ".iff"),
		HASH_NAME_LANGUAGE_SUFFIX("StrategyDiagrams_", ".iff"),
		HASH_NAME_LANGUAGE_SUFFIX("loading_", ".iff"),
	END_HASH_NAME_TABLE(nhl2k8_ps2)
} // namespace vc::archive
