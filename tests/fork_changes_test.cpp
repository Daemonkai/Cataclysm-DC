#include <sstream>
#include <string>

#include "activity_type.h"
#include "avatar.h"
#include "cata_catch.h"
#include "character.h"
#include "coordinates.h"
#include "flexbuffer_json.h"
#include "item.h"
#include "item_location.h"
#include "iuse.h"
#include "json.h"
#include "json_loader.h"
#include "map.h"
#include "map_helpers.h"
#include "options.h"
#include "player_activity.h"
#include "player_helpers.h"
#include "point.h"
#include "skill.h"
#include "type_id.h"

static const activity_id ACT_JACKHAMMER( "ACT_JACKHAMMER" );

static const itype_id itype_jackhammer( "jackhammer" );

static const skill_id skill_bashing( "bashing" );
static const skill_id skill_cutting( "cutting" );
static const skill_id skill_melee( "melee" );
static const skill_id skill_throw( "throw" );

static const ter_str_id ter_t_concrete_wall( "t_concrete_wall" );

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
