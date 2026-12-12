// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rich4 {

// One %s/%d argument of an original timed message box (fcn_00440cac / fcn_00441f73). The core
// only knows ids; the app turns them into the names the original printed.
struct BoxArgument {
    enum class Kind : std::uint8_t {
        number,   // %d
        player,   // player slot 0..3: character name
        card,     // card id 1..30
        tool,     // tool id 1..13
        object,   // map object kind 1..18 (_rich4_god_names: 小財神 ... 定時炸彈)
        fee,      // fee table 0x47517c index 0..12 (過路費 ... 購物費)
        property, // 2000+land / 4000+facility: street or facility name
        company,  // commercial id: company name
        stock,    // stock index 0..11
    };
    Kind kind = Kind::number;
    std::int32_t value = 0;
    bool operator==(const BoxArgument &) const = default;

    static BoxArgument number(std::int32_t v) { return {Kind::number, v}; }
    static BoxArgument player(std::size_t slot) { return {Kind::player, static_cast<std::int32_t>(slot)}; }
    static BoxArgument card(unsigned id) { return {Kind::card, static_cast<std::int32_t>(id)}; }
    static BoxArgument tool(unsigned id) { return {Kind::tool, static_cast<std::int32_t>(id)}; }
    static BoxArgument object(unsigned kind) { return {Kind::object, static_cast<std::int32_t>(kind)}; }
    static BoxArgument fee(unsigned index) { return {Kind::fee, static_cast<std::int32_t>(index)}; }
    static BoxArgument property(unsigned code) { return {Kind::property, static_cast<std::int32_t>(code)}; }
    static BoxArgument company(unsigned id) { return {Kind::company, static_cast<std::int32_t>(id)}; }
    static BoxArgument stock(unsigned index) { return {Kind::stock, static_cast<std::int32_t>(index)}; }
};

// An original message box: the Big5 format string (as UTF-8), its arguments, how long it holds,
// and, for fcn_00441f73, the card whose art is shown with it (0 = plain box). `style` bubble
// shows the text as the player's own speech bubble (_rich4_player_say with a literal line);
// bank_clerk as the loan-desk clerk's balloon in the bank office (fcn_0043695e).
struct MessageBox {
    enum class Style : std::uint8_t { box, bubble, bank_clerk };
    std::string format;
    std::vector<BoxArgument> arguments;
    std::uint32_t ms = 1500;
    std::uint8_t card = 0;
    Style style = Style::box;
    bool operator==(const MessageBox &) const = default;
};

// Fee names of the original fee table (0x47517c), shared by toll and god boxes.
inline constexpr std::uint8_t fee_toll = 0;            // 過路費
inline constexpr std::uint8_t facility_fee(std::uint8_t type) noexcept { // 0x47528b
    constexpr std::uint8_t table[]{0, 5, 12, 2, 6};
    return type < 5 ? table[type] : 0;
}
inline constexpr std::uint8_t company_fee(std::uint8_t type) noexcept { // 0x47528e
    constexpr std::uint8_t table[]{2, 6, 0, 8, 7, 3, 2, 0, 0, 0, 0, 9, 0};
    return type < 13 ? table[type] : 0;
}

} // namespace rich4
