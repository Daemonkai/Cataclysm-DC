#include <algorithm>
#include <sstream>
#include <string>

#include "activity_type.h"
#include "avatar.h"
#include "bodypart.h"
#include "calendar.h"
#include "cata_catch.h"
#include "character.h"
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
#include "mapbuffer.h"
#include "options.h"
#include "overmapbuffer.h"
#include "player_activity.h"
#include "player_helpers.h"
#include "point.h"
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

static const skill_id skill_bashing( "bashing" );
static const skill_id skill_cutting( "cutting" );
static const skill_id skill_melee( "melee" );
static const skill_id skill_throw( "throw" );

static const ter_str_id ter_t_concrete_wall( "t_concrete_wall" );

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
    for( const skill_id &sk : { skill_bashing, skill_cutting, skill_melee, skill_throw } ) {
        guy.set_skill_level( sk, 10 );
    }
    guy.reset();
    CHECK( guy.get_str() == normal_str + 4 );
}
