#include <algorithm>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "activity_type.h"
#include "avatar.h"
#include "bodypart.h"
#include "calendar.h"
#include "cata_catch.h"
#include "cata_scope_helpers.h"
#include "character.h"
#include "character_creator_ui.h"
#include "coordinates.h"
#include "flexbuffer_json.h"
#include "game.h"
#include "harvest.h"
#include "item.h"
#include "item_location.h"
#include "iuse.h"
#include "json.h"
#include "json_loader.h"
#include "map.h"
#include "map_helpers.h"
#include "map_helpers_tests.h"
#include "mapbuffer.h"
#include "messages.h"
#include "monster.h"
#include "mutation.h"
#include "options.h"
#include "options_helpers.h"
#include "overmap.h"
#include "overmapbuffer.h"
#include "player_activity.h"
#include "player_difficulty.h"
#include "player_helpers.h"
#include "point.h"
#include "profession.h"
#include "regional_settings.h"
#include "scenario.h"
#include "skill.h"
#include "type_id.h"

static const activity_id ACT_JACKHAMMER( "ACT_JACKHAMMER" );

static const efftype_id effect_bleed( "bleed" );
static const efftype_id effect_dermatik( "dermatik" );

static const harvest_id harvest_list_zombie_humanoid( "zombie_humanoid" );
static const harvest_id harvest_list_zombie_kevlar( "zombie_kevlar" );
static const harvest_id harvest_list_zombie_nomex( "zombie_nomex" );

static const itype_id itype_bone_tainted( "bone_tainted" );
static const itype_id itype_jackhammer( "jackhammer" );

static const material_id material_bone( "bone" );

static const morale_type morale_killer_has_killed( "morale_killer_has_killed" );

static const mtype_id mon_zombie( "mon_zombie" );

static const option_slider_id world_cities( "world_cities" );
static const option_slider_id world_difficulty( "world_difficulty" );
static const option_slider_id world_forests( "world_forests" );
static const option_slider_id world_random_npcs( "world_random_npcs" );

static const profession_id profession_archaeologist( "archaeologist" );
static const profession_id profession_death_row_convict( "death_row_convict" );
static const profession_id profession_millionaire( "millionaire" );

static const region_settings_city_id region_settings_city_default( "default" );
static const region_settings_city_id region_settings_city_other( "other" );

static const region_settings_forest_id region_settings_forest_default( "default" );

static const skill_id skill_bashing( "bashing" );
static const skill_id skill_cutting( "cutting" );
static const skill_id skill_melee( "melee" );
static const skill_id skill_throw( "throw" );

static const ter_str_id ter_t_concrete_wall( "t_concrete_wall" );

static const trait_id trait_ADRENALINE( "ADRENALINE" );
static const trait_id trait_ANIMALDISCORD( "ANIMALDISCORD" );
static const trait_id trait_ANIMALEMPATH( "ANIMALEMPATH" );
static const trait_id trait_KILLER( "KILLER" );
static const trait_id trait_THICKSKIN( "THICKSKIN" );
static const trait_id trait_THINSKIN( "THINSKIN" );

static const vitamin_id vitamin_dermatik_larva_size( "dermatik_larva_size" );

static bool drops( const harvest_id &corpse, const std::string &what )
{
    return std::any_of( corpse->begin(), corpse->end(), [&what]( const harvest_entry & entry ) {
        return entry.drop == what;
    } );
}

TEST_CASE( "skill_training_can_be_switched_off", "[fork][skill]" )
{
    clear_avatar();
    Character &guy = get_player_character();
    SkillLevel &level = guy.get_skill_level_object( skill_melee );
    REQUIRE( level.isTraining() );

    level.toggleTraining();
    guy.practice( skill_melee, 1000 );
    CHECK( level.exercise( true ) == 0 );
    CHECK( level.level() == 0 );

    std::ostringstream os;
    JsonOut jsout( os );
    level.serialize( jsout );
    SkillLevel loaded;
    loaded.deserialize( json_loader::from_string( os.str() ).get_object() );
    CHECK_FALSE( loaded.isTraining() );

    level.toggleTraining();
    guy.practice( skill_melee, 1000 );
    CHECK( ( level.level() > 0 || level.exercise( true ) > 0 ) );
}

TEST_CASE( "kill_xp_gives_upgrade_points", "[fork]" )
{
    clear_avatar();
    avatar &guy = get_avatar();
    guy.spent_upgrade_points = 0;
    guy.kill_xp = 299;
    CHECK( guy.free_upgrade_points() == 0 );
    guy.kill_xp = 2700;
    CHECK( guy.free_upgrade_points() == 3 );
    guy.spent_upgrade_points = 2;
    CHECK( guy.free_upgrade_points() == 1 );
    guy.spent_upgrade_points = 0;
    guy.kill_xp = 0;
}

TEST_CASE( "jackhammers_break_walls", "[fork]" )
{
    clear_avatar();
    clear_map();
    map &here = get_map();
    Character &guy = get_player_character();
    const tripoint_bub_ms wall = guy.pos_bub() + point::east;
    here.ter_set( wall, ter_t_concrete_wall );

    item hammer = tool_with_ammo( itype_jackhammer, 1200 );
    guy.set_wielded_item( hammer );
    item_location wielded = guy.get_wielded_item();
    CHECK( iuse::jackhammer( &guy, wielded, wall ).has_value() );
    CHECK( guy.activity.id() == ACT_JACKHAMMER );
    guy.cancel_activity();
}

TEST_CASE( "stats_are_not_capped", "[fork]" )
{
    clear_avatar();
    Character &guy = get_player_character();
    guy.set_str_base( 30 );
    CHECK( guy.get_str_base() == 30 );
    guy.mod_str_bonus( 30 );
    CHECK( guy.get_str() == 60 );
    clear_avatar();
}

TEST_CASE( "world_options_are_back", "[fork][creation]" )
{
    const std::vector<std::string> names = {
        "CITY_SIZE", "CITY_SPACING", "FOREST_SIZE", "SPAWN_DENSITY", "ITEM_SPAWNRATE", "NPC_SPAWNTIME",
        "EVOLUTION_INVERSE_MULTIPLIER", "MONSTER_SPEED", "MONSTER_RESILIENCE", "SEASON_LENGTH",
        "CONSTRUCTION_SCALING", "ETERNAL_SEASON", "ETERNAL_TIME_OF_DAY", "CHARACTER_POINT_POOLS",
        "INITIAL_STAT_POINTS", "INITIAL_TRAIT_POINTS", "INITIAL_SKILL_POINTS", "MAX_TRAIT_POINTS",
        "SKILL_TRAINING_SPEED", "PROFICIENCY_TRAINING_SPEED", "SKILL_RUST", "RAD_MUTATION"
    };
    for( const std::string &name : names ) {
        CAPTURE( name );
        const options_manager::cOpt &opt = get_options().get_option( name );
        CHECK( opt.getPage() == "world_default" );
        CHECK_FALSE( opt.is_hidden() );
        CHECK_FALSE( opt.getMenuText().empty() );
    }
    CHECK( world_cities->count() == 7 );
    CHECK( world_forests->count() == 5 );
    CHECK( world_difficulty->count() == 7 );
    CHECK( world_random_npcs->count() == 5 );
}

TEST_CASE( "city_and_forest_options_change_the_normal_region", "[fork][creation]" )
{
    override_option city_size( "CITY_SIZE", "2" );
    override_option city_spacing( "CITY_SPACING", "7" );

    region_settings_city normal;
    normal.id = region_settings_city_default;
    normal.finalize();
    CHECK( normal.city_size == 2 );
    CHECK( normal.city_spacing == 7 );

    region_settings_city other;
    other.id = region_settings_city_other;
    other.finalize();
    CHECK( other.city_size == 8 );
    CHECK( other.city_spacing == 4 );

    const auto forest = []( const std::string & size ) {
        override_option forest_size( "FOREST_SIZE", size );
        region_settings_forest ret;
        ret.id = region_settings_forest_default;
        ret.max_forest = 0.395f;
        ret.finalize();
        return ret.noise_threshold_forest;
    };
    CHECK( forest( "0" ) > 1.0 );
    CHECK( forest( "4" ) > forest( "8" ) );
    CHECK( forest( "8" ) == Approx( 0.25 ) );
    CHECK( forest( "14" ) < forest( "8" ) );
}

// Run it with --option_overrides=CITY_SIZE:0 and so on to see what the options do.
TEST_CASE( "creation_options_shape_the_world", "[.][fork][creation]" )
{
    overmap_buffer.clear();
    Messages::clear_messages();
    int forests = 0;
    int shelters = 0;
    int cities = 0;
    int city_sizes = 0;
    const int overmaps = 2;
    for( int i = 0; i < overmaps; i++ ) {
        const overmap &om = overmap_buffer.get( point_abs_om( i, 0 ) );
        for( int x = 0; x < OMAPX; x++ ) {
            for( int y = 0; y < OMAPY; y++ ) {
                const std::string ter = om.ter( { x, y, 0 } ).id().str();
                forests += ter.compare( 0, 6, "forest" ) == 0;
                shelters += ter.compare( 0, 8, "shelter_" ) == 0 || ter == "shelter";
            }
        }
        cities += om.cities.size();
        for( const city &c : om.cities ) {
            city_sizes += c.size;
        }
    }
    WARN( "forest " << 100 * forests / ( overmaps * OMAPX * OMAPY ) << "%, cities " << cities <<
          ", sizes together " << city_sizes << ", shelters " << shelters << ", overmaps " <<
          overmap_buffer.get_overmap_count() );
    for( const std::pair<std::string, std::string> &msg : Messages::recent_messages( 1000 ) ) {
        if( msg.second.find( "could not be placed" ) != std::string::npos ) {
            FAIL_CHECK( msg.second );
        }
    }
    if( get_option<int>( "CITY_SIZE" ) == 0 ) {
        CHECK( cities == 0 );
    } else {
        CHECK( cities > 0 );
        CHECK( shelters > 0 );
    }
    if( get_option<int>( "FOREST_SIZE" ) == 0 ) {
        // some places bring a few trees along
        CHECK( forests < 10 * OMAPX );
    } else {
        CHECK( forests > 10 * OMAPX );
    }
    overmap_buffer.clear();
}

TEST_CASE( "skill_rust_can_be_switched_off", "[fork][creation][skill]" )
{
    clear_avatar();
    Character &guy = get_player_character();
    const auto level_after_a_year = [&guy]( const std::string & rust ) {
        clear_avatar();
        override_option opt( "SKILL_RUST", rust );
        guy.set_skill_level( skill_melee, 3 );
        restore_on_out_of_scope restore_turn( calendar::turn );
        for( int day = 100; day < 465; day++ ) {
            // rust happens at midnight
            calendar::turn = calendar::turn_zero + 1_days * day;
            guy.update_body( calendar::turn, calendar::turn );
        }
        const SkillLevel &melee = guy.get_skill_level_object( skill_melee );
        return std::make_pair( melee.level(), melee.rustAccumulator() );
    };
    const std::pair<int, int> vanilla = level_after_a_year( "vanilla" );
    CHECK( vanilla.first < 3 );
    CHECK( vanilla.second > 0 );
    CHECK( level_after_a_year( "capped" ).first == 3 );
    const std::pair<int, int> off = level_after_a_year( "off" );
    CHECK( off.first == 3 );
    CHECK( off.second == 0 );
    clear_avatar();
}

TEST_CASE( "point_pools_limit_new_characters", "[fork][creation]" )
{
    clear_avatar();
    avatar &guy = get_avatar();
    guy.prof = profession::generic();
    set_scenario( scenario::generic() );

    CHECK( char_creation::allowed_pools().front() == pool_type::FREEFORM );
    CHECK( char_creation::allowed_pools().size() == 3 );
    {
        override_option only_one( "CHARACTER_POINT_POOLS", "one_pool" );
        CHECK( char_creation::allowed_pools() == std::vector<pool_type> { pool_type::ONE_POOL } );
    }

    // 6 stat points and 2 skill points by default
    guy.set_str_base( 14 );
    CHECK( char_creation::pool_problem( guy, pool_type::ONE_POOL ).empty() );
    CHECK_FALSE( char_creation::pool_problem( guy, pool_type::MULTI_POOL ).empty() );
    guy.set_str_base( 15 );
    CHECK( char_creation::pool_problem( guy, pool_type::FREEFORM ).empty() );
    CHECK_FALSE( char_creation::pool_problem( guy, pool_type::ONE_POOL ).empty() );
    {
        override_option more( "INITIAL_STAT_POINTS", "20" );
        CHECK( char_creation::pool_problem( guy, pool_type::ONE_POOL ).empty() );
        CHECK( char_creation::pool_problem( guy, pool_type::MULTI_POOL ).empty() );
    }

    {
        // the No Hope mod does this
        override_option less( "INITIAL_TRAIT_POINTS", "-10" );
        CHECK( get_option<int>( "INITIAL_TRAIT_POINTS" ) == -10 );
    }

    override_option no_traits( "MAX_TRAIT_POINTS", "1" );
    CHECK( char_creation::trait_limit_problem( guy, trait_KILLER, pool_type::FREEFORM ).empty() );
    CHECK_FALSE( char_creation::trait_limit_problem( guy, trait_KILLER, pool_type::ONE_POOL ).empty() );
    CHECK( char_creation::trait_limit_problem( guy, trait_ANIMALEMPATH, pool_type::ONE_POOL ).empty() );

    // the convict gets Killer Drive for free
    guy.prof = &profession_death_row_convict.obj();
    guy.toggle_trait( trait_KILLER );
    CHECK( char_creation::trait_limit_problem( guy, trait_ANIMALEMPATH, pool_type::ONE_POOL ).empty() );
    guy.prof = profession::generic();
    CHECK_FALSE( char_creation::trait_limit_problem( guy, trait_ANIMALEMPATH,
                 pool_type::ONE_POOL ).empty() );
    clear_avatar();
}

TEST_CASE( "start_date_can_be_random", "[fork][creation]" )
{
    const scenario *scen = scenario::generic();
    scen->reset_calendar();
    const time_duration survived = scen->start_of_game() - scen->start_of_cataclysm();
    const int hour = hour_of_day<int>( scen->start_of_game() );
    std::map<int, int> seasons;
    for( int i = 0; i < 200; i++ ) {
        scen->randomize_calendar();
        CHECK( scen->start_of_game() - scen->start_of_cataclysm() == survived );
        CHECK( hour_of_day<int>( scen->start_of_game() ) == hour );
        CHECK( scen->start_of_cataclysm() >= calendar::turn_zero );
        seasons[season_of_year( scen->start_of_game() )]++;
    }
    CHECK( seasons.size() == 4 );
    scen->reset_calendar();
}

TEST_CASE( "removed_character_choices_are_back", "[fork][creation]" )
{
    for( const trait_id &tr : {
             trait_ADRENALINE, trait_ANIMALDISCORD, trait_ANIMALEMPATH, trait_KILLER, trait_THICKSKIN,
             trait_THINSKIN
         } ) {
        CAPTURE( tr.str() );
        REQUIRE( tr.is_valid() );
        CHECK( tr->startingtrait );
    }
    CHECK( profession_archaeologist.is_valid() );
    REQUIRE( profession_millionaire.is_valid() );
    CHECK( profession_millionaire->starting_cash().value_or( 0 ) > 0 );

    // nothing is locked behind achievements
    CHECK( get_options().get_option( "META_PROGRESS" ).getDefaultText( false ).find(
               "alse" ) != std::string::npos );
    override_option unlocked( "META_PROGRESS", "false" );
    for( const profession &prof : profession::get_all() ) {
        if( !prof.is_hobby() && !prof.has_hard_requirement() ) {
            CAPTURE( prof.ident().str() );
            CHECK( prof.can_pick().success() );
        }
    }

    CHECK( CHARACTER_STAT_MAX == 99 );
}

TEST_CASE( "killer_drive_enjoys_killing", "[fork][creation]" )
{
    clear_map();
    clear_avatar();
    avatar &guy = get_avatar();
    guy.toggle_trait( trait_KILLER );
    REQUIRE( guy.has_trait( trait_KILLER ) );
    REQUIRE_FALSE( guy.has_morale( morale_killer_has_killed ) );
    monster &zed = spawn_test_monster( mon_zombie.str(), guy.pos_bub() + tripoint_rel_ms::east );
    zed.die( &get_map(), &guy );
    CHECK( guy.has_morale( morale_killer_has_killed ) > 0 );
    clear_avatar();
}

TEST_CASE( "zombie_parts_are_useful", "[fork]" )
{
    CHECK( drops( harvest_list_zombie_humanoid, "sinew" ) );
    CHECK( drops( harvest_list_zombie_kevlar, "sheet_kevlar" ) );
    CHECK( drops( harvest_list_zombie_nomex, "sheet_nomex" ) );
    // the charcoal kiln only takes wood and bone
    CHECK( item( itype_bone_tainted ).made_of( material_bone ) > 0 );
}

TEST_CASE( "dermatik_birth_is_survivable", "[fork]" )
{
    clear_avatar();
    clear_map();
    Character &guy = get_player_character();
    const bodypart_id arm( "arm_l" );
    guy.add_effect( effect_dermatik, 1_days, arm );
    guy.vitamin_set( vitamin_dermatik_larva_size, 1440 );
    guy.remove_effect( effect_dermatik );

    CHECK_FALSE( guy.is_dead_state() );
    CHECK( guy.get_part_hp_cur( arm ) < guy.get_part_hp_max( arm ) );
    CHECK( guy.has_effect( effect_bleed, arm ) );
    clear_avatar();
    clear_map();
}

// Loads the game data again, so run it alone
TEST_CASE( "saving_works_after_loading_again", "[.][fork]" )
{
    clear_avatar();
    clear_map();
    g->save_is_dirty = true;
    CHECK_FALSE( g->save() );
    // like leaving a game
    MAPBUFFER.clear();
    overmap_buffer.clear();
    g->setup();
    CHECK_FALSE( g->save_is_dirty );
}

// Needs --mods=StatsThroughSkills,stats_through_kills,speedydex
TEST_CASE( "stats_mods_work", "[.][fork][stats_mods]" )
{
    clear_avatar();
    Character &guy = get_player_character();
    CHECK( get_option<bool>( "STATS_THROUGH_KILLS" ) );

    guy.set_dex_base( 12 );
    guy.reset();
    const int normal_speed = guy.get_speed_bonus();
    guy.set_dex_base( 16 );
    guy.reset();
    CHECK( guy.get_speed_bonus() == normal_speed + 8 );

    const int normal_str = guy.get_str();
    for( const skill_id &sk : {
             skill_bashing, skill_cutting, skill_melee, skill_throw
         } ) {
        guy.set_skill_level( sk, 10 );
    }
    guy.reset();
    CHECK( guy.get_str() == normal_str + 4 );
}
