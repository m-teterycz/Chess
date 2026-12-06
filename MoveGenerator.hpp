#pragma once

#include <array>
#include <span>
#include <cstdint>
#include "Move.hpp"
#include "MoveHistory.hpp"

class Board;

class MoveGenerator{
    public:
        bool checkEnemy(char piece1, char piece2);
        bool checkValidMove(int pos, int move, const Board &board);
        static constexpr bool checkValidBounds(int destination);
        bool isSquareAttacked(int king_pos, char attacking_color, const Board &board);
        char getPieceColor(int pos, const Board& board);
        
        std::uint64_t perft(int depth, Board &board);
        int getKingPos(char color, const Board &board);
        void generateValidSlidingMoves(int pos, std::span<const int> offsets, const Board &board, std::array<Move, 256>& moves, int& move_count);
        void generateValidHopMoves(int pos, std::span<const int> offsets, const Board &board, std::array<Move, 256>& moves, int& move_count);
        void generateCastlingMoves(int pos, const Board &board, std::array<Move, 256>& moves, int& move_count);
        void generatePseudoLegalMoves(int pos, char type, const Board &board, std::array<Move, 256>& moves, int& move_count);
        void generateLegalMoves(Board &board, std::array<Move, 256>& legal_moves, int& move_count);
        MoveHistory simulateMove(Move move, Board &board);
        void undoMove(const MoveHistory &history, Board &board);
};