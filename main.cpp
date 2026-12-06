#include <iostream>
#include <string>
#include <algorithm>

#include "Board.hpp"
#include "MoveGenerator.hpp"
#include "Move.hpp"
#include "Search.hpp"

bool onBoard(int pos) {
    return pos >= 0 && pos < 128 && (pos & 0x88) == 0;
}

int main() {
    Board board("");
    MoveGenerator generator;
    Search MoveSearch;

    std::string command;

    while (std::cin >> command) {

        if (command == "BOARD") {
            for (int row = 0; row < 8; row++) {
                for (int col = 0; col < 8; col++) {
                    std::cout << board.squares[row * 16 + col];
                }
            }
            std::cout << '\n' << std::flush;
        }

        else if (command == "MOVES") {
            int pos;
            int move_count = 0;
            std::array<Move, 256> legal_moves;

            if (!(std::cin >> pos)) break;

            if (!onBoard(pos) || board.squares[pos] == '.') {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            generator.generateLegalMoves(
                board, legal_moves, move_count
            );

            for (int i = 0; i < move_count; i++) {
                const Move& move = legal_moves[i];

                if (move.from == pos){
                    std::cout << move.to << ' ';
                }
            }
            std::cout << '\n' << std::flush;
        }

        else if (command == "MOVE") {
            int from, to;
            char promotion;
            int move_count = 0;

            std::array<Move, 256> legal_moves;

            if (!(std::cin >> from >> to >> promotion)) break;

            // Check that the positions are valid
            if (!onBoard(from) || !onBoard(to) ||
                board.squares[from] == '.') {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            // Check that the piece belongs to the current player
            if (generator.getPieceColor(from, board) != board.turn) {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            // Generate legal moves
            generator.generateLegalMoves(
                board, legal_moves, move_count
            );

            // Find a move matching the requested destination and promotion
            auto it = std::find_if(
                legal_moves.begin(),
                legal_moves.begin() + move_count,
                [from, to, promotion](const Move& move) {
                    return move.from == from &&
                        move.to == to &&
                        move.promotion == promotion;
                }
            );

            // Check whether the move exists
            if (it == legal_moves.begin() + move_count) {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            // Execute the move
            board.moveTo(*it);

            std::cout << "OK\n" << std::flush;
        }

        else if (command == "GETATTACKEDSQUARES") {
            int pos;
            char attacking_color;

            if (!(std::cin >> pos >> attacking_color)) break;

            if (!onBoard(pos) ||
                (attacking_color != 'W' && attacking_color != 'b')) {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            bool attacked = generator.isSquareAttacked(
                pos, attacking_color, board
            );

            std::cout << (attacked ? "1" : "0") << '\n' << std::flush;
        }

        else if (command == "PERFT") {
            int depth;

            if (!(std::cin >> depth)) break;

            if (depth < 0 || depth > 7) {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            auto nodes = generator.perft(depth, board);

            std::cout << nodes << '\n' << std::flush;
        }

        else if (command == "BESTMOVE"){
            int depth;
            int nodes_searched = 0;
            std::cin >> depth;

            if (depth < 0 || depth > 8) {
                std::cout << "ERR\n" << std::flush;
                continue;
            }

            auto best_move = MoveSearch.findBestMove(depth, board, nodes_searched);
            std::cout << best_move.from << ' ' << best_move.to << ' ' << best_move.promotion << ' ' << nodes_searched << '\n' << std::flush;
        }

        else if (command == "SETBOARD"){
            std::string FEN;
            std::getline(std::cin >> std::ws, FEN);

            board = Board(FEN);
            std::cout << "SUCCESS" << std::endl;
        }

        else if (command == "GETTURN"){
            std::cout << board.turn << std::endl;
        }

        else if (command == "QUIT") {
            std::cout << "BYE\n" << std::flush;
            break;
        }
        
        else {
            std::cout << "ERR\n" << std::flush;
        }
    }

    return 0;
}