#pragma once

#include <array>
#include "Move.hpp"

struct MoveHistory{
    Move move_made;
    bool en_passanted;
    bool castle_move;
    char captured_piece;
    int original_en_passant_square;
    std::array<bool, 4> original_castling_rights;
};