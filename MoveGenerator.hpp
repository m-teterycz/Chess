#pragma once

#include <vector>
#include <span>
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
        
        int perft(int depth, Board &board);
        int getKingPos(char color, const Board &board);
        void generateValidSlidingMoves(int pos, std::span<const int> offsets, const Board &board, std::vector<Move>& moves);
        void generateValidHopMoves(int pos, std::span<const int> offsets, const Board &board, std::vector<Move>& moves);
        void generateCastlingMoves(int pos, const Board &board, std::vector<Move>& moves);
        void generatePseudoLegalMoves(int pos, char type, const Board &board, std::vector<Move>& moves);
        void generateLegalMoves(int pos, char type, Board &board, std::vector<Move>& legal_moves, std::vector<Move>& pseudo_legal_moves);
        MoveHistory simulateMove(Move move, Board &board);
        void undoMove(const MoveHistory &history, Board &board);
};