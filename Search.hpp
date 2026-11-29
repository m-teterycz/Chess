#pragma once

#include <unordered_map>
#include <array>

#include "Board.hpp"
#include "MoveGenerator.hpp"


class Search{
private:
    MoveGenerator generator;
    static constexpr int MAX_PLY = 64;
    std::vector<std::vector<Move>> move_stack;
    std::vector<Move> pseudo_buffer;

public:
    std::array<int, 128> piece_values{};
    Search(){
        move_stack.resize(MAX_PLY);
        for (int ply = 0; ply < MAX_PLY; ++ply) {
            move_stack[ply].reserve(256);
        }
        pseudo_buffer.reserve(32);

        piece_values['P'] = 100;
        piece_values['N'] = 320;
        piece_values['B'] = 330;
        piece_values['R'] = 500;
        piece_values['Q'] = 900;
        piece_values['K'] = 0;

        piece_values['p'] = -100;
        piece_values['n'] = -320;
        piece_values['b'] = -330;
        piece_values['r'] = -500;
        piece_values['q'] = -900;
        piece_values['k'] = 0;
    }


    static constexpr std::array<int, 64> white_pawn_position_table = {
        0,  0,  0,  0,  0,  0,  0,  0,
        50, 50, 50, 50, 50, 50, 50, 50,
        10, 10, 20, 30, 30, 20, 10, 10,
        5,  5, 10, 25, 25, 10,  5,  5,
        0,  0,  5, 20, 20,  5,  0,  0,
        5,  5, 10, 10, 10, 10,  5,  5,
        5,  5,  5,-10,-10,  5,  5,  5,
        0,  0,  0,  0,  0,  0,  0,  0
    };

    static constexpr std::array<int, 64> white_knight_position_table = {
       -40,-30,-20,-20,-20,-20,-30,-40,
       -30,-10,  0,  0,  0,  0,-10,-30,
       -20,  0, 10, 12, 12, 10,  0,-20,
       -20,  5, 15, 20, 20, 15,  5,-20,
       -20,  5, 15, 20, 20, 15,  5,-20,
       -20,  0, 10, 15, 15, 10,  0,-20,
       -30,-10,  0,  5,  5,  0,-10,-30,
       -40,-30,-20,-20,-20,-20,-30,-40
    };

    static constexpr std::array<int, 64> white_bishop_position_table = {
       -20,-10,-10,-10,-10,-10,-10,-20,
       -10,  0,  0,  0,  0,  0,  0,-10,
       -10,  0, 10, 10, 10, 10,  0,-10,
       -10,  5, 10, 12, 12, 10,  5,-10,
       -10,  5, 10, 12, 12, 10,  5,-10,
       -10, 10, 10, 10, 10, 10, 10,-10,
       -10,  5,  0,  0,  0,  0,  5,-10,
       -20,-10,-10,-10,-10,-10,-10,-20
    };

    static constexpr std::array<int, 64> white_rook_position_table = {
        0,  0,  0,  5,  5,  0,  0,  0,
        8, 10, 10, 10, 10, 10, 10,  8,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  5,  5,  0,  0,  0
    };

    static constexpr std::array<int, 64> white_queen_position_table = {
       -15,-10,-10, -5, -5,-10,-10,-15,
       -10,  0,  0,  0,  0,  0,  0,-10,
       -10,  0,  5,  5,  5,  5,  0,-10,
        -5,  0,  5,  5,  5,  5,  0, -5,
        -5,  0,  5,  5,  5,  5,  0, -5,
       -10,  0,  5,  5,  5,  5,  0,-10,
       -10,  0,  0,  0,  0,  0,  0,-10,
       -15,-10,-10, -5, -5,-10,-10,-15
    };

    static constexpr std::array<int, 64> white_king_position_table_early = {
       -30,-40,-40,-50,-50,-40,-40,-30,
       -30,-40,-40,-50,-50,-40,-40,-30,
       -30,-40,-40,-50,-50,-40,-40,-30,
       -30,-40,-40,-50,-50,-40,-40,-30,
       -20,-30,-30,-40,-40,-30,-30,-20,
       -10,-20,-20,-20,-20,-20,-20,-10,
        20, 20,  0,  0,  0,  0, 20, 20,
        20, 30, 10,  0,  0, 10, 30, 20
    };

    static constexpr std::array<int, 64> white_king_position_table_endgame = {
        -50,-40,-30,-20,-20,-30,-40,-50,
        -30,-20,-10,  0,  0,-10,-20,-30,
        -30,-10, 20, 30, 30, 20,-10,-30,
        -30,-10, 30, 40, 40, 30,-10,-30,
        -30,-10, 30, 40, 40, 30,-10,-30,
        -30,-10, 20, 30, 30, 20,-10,-30,
        -30,-30,  0,  0,  0,  0,-30,-30,
        -50,-30,-30,-30,-30,-30,-30,-50
    };

    int evaluate(const Board &board);
    int positionalEvaluation(int pos, const Board &board);
    int to64(int pos);
    int negamax(int depth, int alpha, int beta, int ply, Board &board);
    Move findBestMove(int depth, Board &board);
};