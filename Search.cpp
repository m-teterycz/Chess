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

int Search::negamax(int depth, int alpha, int beta, int ply, Board &board){ // Alpha is the best score initial player can get and beta is the best score the other player can get
    constexpr int INF = 2000000;
    constexpr int MATE = 1000000;

    if (depth == 0){
        int color = (board.turn == 'W') ? 1 : -1;
        return color * evaluate(board);
    }

    std::vector<Move>& legal_moves = move_stack[ply];
    legal_moves.clear();
    int score = -INF;
    int best_score = -INF;

    for (int i = 0; i < board.squares.size(); i++){
        if (i & 0x88){
            i += 7;
            continue;
        }

        char piece = board.squares[i];
        if (piece == '.' || board.turn != generator.getPieceColor(i, board)){ // checks if the square is valid, the piece is the player's and its not an empty square
            continue;
        }

        generator.generateLegalMoves(i, piece, board, legal_moves, pseudo_buffer);
    }

    for (const auto& move : legal_moves){
        MoveHistory history = generator.simulateMove(move, board);
        score = -negamax(depth - 1, -beta, -alpha, ply + 1, board);
        generator.undoMove(history, board);

        best_score = std::max(score, best_score);
        alpha = std::max(alpha, score);

        if (alpha >= beta){
            break;
        }
    }

    if (legal_moves.empty()){
        char color = (board.turn == 'W') ? 'b' : 'W';
        int king_pos = generator.getKingPos(board.turn, board);
        if (generator.isSquareAttacked(king_pos, color, board)){
            return -MATE + ply; // prefers faster mates.
        }else{
            return 0;
        }
    }
    return best_score;
}

Move Search::findBestMove(int depth, Board &board){
    constexpr int INF = 2000000;

    int alpha = -INF;
    int beta = INF;
    int best_score = -INF;
    Move best_move;

    std::vector<Move>& legal_moves = move_stack[0];
    legal_moves.clear();

    for (int i = 0; i < board.squares.size(); i++){
        if (i & 0x88){
            i += 7;
            continue;
        }
        char piece = board.squares[i];
        if (piece == '.' || board.turn != generator.getPieceColor(i, board)){
            continue;
        }

        generator.generateLegalMoves(i, piece, board, legal_moves, pseudo_buffer);
    }

    for (const auto& move : legal_moves){
        MoveHistory history = generator.simulateMove(move, board);
        int score = -negamax(depth - 1, -beta, -alpha, 1, board);
        generator.undoMove(history, board);

        if (score > best_score){
            best_move = move;
            best_score = score;
        }
        alpha = std::max(alpha, score);
    }    
    return best_move;
}

