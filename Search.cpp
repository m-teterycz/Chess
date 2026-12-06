#include "Search.hpp"
#include "MoveHistory.hpp"

int Search::to64(int pos){
    return ((pos >> 4) << 3) | (pos & 7);
}

int Search::evaluate(const Board &board){
    int evaluation = 0;
    
    for (int i = 0; i < board.squares.size(); i++){
        if (i & 0x88){
            i += 7;
            continue;
        }

        if (board.squares[i] != '.'){
            evaluation += piece_values[board.squares[i]] + positionalEvaluation(i, board);
        }
    }
    return evaluation;
}

int Search::positionalEvaluation(int pos, const Board &board){
    char piece_type = board.squares[pos];
    pos = to64(pos);
    switch (piece_type){
        case 'P':
        case 'p':
        {
            if (piece_type == 'P'){
                return white_pawn_position_table[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_pawn_position_table[mirrored_pos];
        }

        case 'N': 
        case 'n':
        {
            if (piece_type == 'N'){
                return white_knight_position_table[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_knight_position_table[mirrored_pos];
        }

        case 'B':
        case 'b':
        {
            if (piece_type == 'B'){
                return white_bishop_position_table[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_bishop_position_table[mirrored_pos];            
        }
        
        case 'R':
        case 'r':
        {
            if (piece_type == 'R'){
                return white_rook_position_table[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_rook_position_table[mirrored_pos];                
        }

        case 'Q':
        case 'q':
        {
            if (piece_type == 'Q'){
                return white_queen_position_table[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_queen_position_table[mirrored_pos];            
        }

        case 'K':
        case 'k':
        {   
            /*
            if (piece_type == 'K'){
                return white_king_position_table_early[pos];
            }
            int mirrored_pos = pos ^ 56;
            return -white_king_position_table_early[mirrored_pos];
            */
            
            if (board.piece_count > 17){
                if (piece_type == 'K'){
                    return white_king_position_table_early[pos];
                }
                int mirrored_pos = pos ^ 56;
                return -white_king_position_table_early[mirrored_pos];
            } else {
                if (piece_type == 'K'){
                    return white_king_position_table_endgame[pos];
                }
                int mirrored_pos = pos ^ 56;
                return -white_king_position_table_endgame[mirrored_pos];
            }            
        }
    }
    return 0;
}

int Search::negamax(int depth, int alpha, int beta, int ply, Board &board, int &nodes_searched){ // Alpha is the best score initial player can get and beta is the best score the other player can get
    nodes_searched++;
    constexpr int INF = 2000000;
    constexpr int MATE = 1000000;

    if (depth == 0){
        int color = (board.turn == 'W') ? 1 : -1;
        return color * evaluate(board);
    }

    std::array<Move, 256> legal_moves;
    int move_count = 0;
    int score = -INF;
    int best_score = -INF;
    int king_pos = (board.turn == 'W') ? board.white_king_pos : board.black_king_pos;

    generator.generateLegalMoves(board, legal_moves, move_count);

    for (int i = 0; i < move_count; i++){
        const Move& move = legal_moves[i];
        MoveHistory history = generator.simulateMove(move, board);
        score = -negamax(depth - 1, -beta, -alpha, ply + 1, board, nodes_searched);
        generator.undoMove(history, board);

        best_score = std::max(score, best_score);
        alpha = std::max(alpha, score);

        if (alpha >= beta){
            break;
        }
    }

    if (move_count == 0){
        char color = (board.turn == 'W') ? 'b' : 'W';
        if (generator.isSquareAttacked(king_pos, color, board)){
            return -MATE + ply; // prefers faster mates.
        }else{
            return 0;
        }
    }
    return best_score;
}

Move Search::findBestMove(int depth, Board &board, int& nodes_searched){
    constexpr int INF = 2000000;

    int alpha = -INF;
    int beta = INF;
    int best_score = -INF;
    int move_count = 0;
    Move best_move;

    std::array<Move, 256> legal_moves;

    generator.generateLegalMoves(board, legal_moves, move_count);

    for (int i = 0; i < move_count; i++){
        const Move& move = legal_moves[i];
        MoveHistory history = generator.simulateMove(move, board);
        int score = -negamax(depth - 1, -beta, -alpha, 1, board, nodes_searched);
        generator.undoMove(history, board);

        if (score > best_score){
            best_move = move;
            best_score = score;
        }
        alpha = std::max(alpha, score);
    }    
    return best_move;
}

