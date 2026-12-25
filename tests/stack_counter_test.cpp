#include <string>
#include <vector>

#include "calendar.h"
#include "cata_catch.h"
#include "coordinates.h"
#include "flexbuffer_json.h"
#include "item.h"
#include "item_location.h"
#include "json_loader.h"
#include "map.h"
#include "map_helpers.h"
#include "map_selector.h"
#include "point.h"
#include "type_id.h"

static const itype_id itype_detergent( "detergent" );
static const itype_id itype_nuts_bolts( "nuts_bolts" );
static const itype_id itype_steel_chunk( "steel_chunk" );
static const itype_id itype_welding_rod_steel( "welding_rod_steel" );

static item load_item( const std::string &json )
{
    item ret;
    ret.deserialize( json_loader::from_string( json ).get_object() );
    return ret;
}

TEST_CASE( "small_parts_stay_in_one_stack", "[item][stack]" )
{
    clear_map();
    map &here = get_map();
    const tripoint_bub_ms spot( 60, 60, 0 );

    const itype_id id = GENERATE( itype_detergent, itype_nuts_bolts, itype_steel_chunk,
                                  itype_welding_rod_steel );
    CAPTURE( id.str() );

    for( int i = 0; i < 100; i++ ) {
        here.add_item_or_charges( spot, item( id, calendar::turn ) );
    }
    REQUIRE( here.i_at( spot ).size() == 1 );
    const item &stack = here.i_at( spot ).only_item();
    CHECK( stack.count() == 100 );
    CHECK( stack.weight() == item( id ).weight() * 100 );
    CHECK( stack.volume() == item( id ).volume() * 100 );
}

TEST_CASE( "stacks_from_old_saves_stay_whole", "[item][stack]" )
{
    const item rods = load_item( R"({ "typeid": "welding_rod_steel", "charges": 15765 })" );
    CHECK( rods.count() == 15765 );
    CHECK( rods.empty() );
}

TEST_CASE( "stacks_split_by_a_save_join_again", "[item][stack]" )
{
    clear_map();
    map &here = get_map();
    const tripoint_bub_ms spot( 60, 60, 0 );
    // each piece was saved as its own item, without charges
    const std::string piece = R"({ "typeid": "welding_rod_steel" })";

    SECTION( "loose pieces" ) {
        for( int i = 0; i < 50; i++ ) {
            here.add_item_or_charges( spot, load_item( piece ) );
        }
    }
    SECTION( "pieces inside the first one" ) {
        std::string inside = piece;
        for( int i = 0; i < 48; i++ ) {
            inside += "," + piece;
        }
        const item first = load_item( R"({ "typeid": "welding_rod_steel", "contents": { "contents": [ )"
                                      R"({ "pocket_type": 8, "contents": [ )" + inside + "], \"_sealed\": false } ] } }" );
        REQUIRE_FALSE( first.empty() );
        here.add_item( spot, first );
        item_location loc( map_cursor( spot ), &here.i_at( spot ).only_item() );
        loc.overflow( here );
    }
    // the pieces from inside fall next to the first one, moving them joins the two
    std::vector<item> fallen( here.i_at( spot ).begin(), here.i_at( spot ).end() );
    CHECK( fallen.size() <= 2 );
    here.i_clear( spot );
    for( const item &it : fallen ) {
        here.add_item_or_charges( spot, it );
    }
    REQUIRE( here.i_at( spot ).size() == 1 );
    CHECK( here.i_at( spot ).only_item().count() == 50 );
}
