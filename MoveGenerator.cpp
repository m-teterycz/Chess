#include "MoveGenerator.hpp"
#include "Board.hpp"
#include "Move.hpp"
#include "MoveHistory.hpp"

#include <array>
#include <cctype>

bool MoveGenerator::checkEnemy(char piece1, char piece2){
    if (piece1 != '.' && piece2 != '.'){
        return isupper(piece1) != isupper(piece2);
    }
    return false;
}

bool constexpr inline MoveGenerator::checkValidBounds(int destination){
    return (destination & 0x88) == 0;
}

bool MoveGenerator::checkValidMove(int pos, int move, const Board &board){
    if (!checkValidBounds(pos) || !checkValidBounds(move)){
        return false;
    }

    char current_piece = board.squares[pos];
    if ((move & 0x88)){ // check if off board
        return false;
    }
    if (board.squares[move] == '.'){
        return true;
    }
    if (!(checkEnemy(board.squares[move], current_piece))){ // Must be a friendly piece
        return false;
    }
    return true;
}

char MoveGenerator::getPieceColor(int pos, const Board& board){
    if (checkValidBounds(pos)){
        if (isupper(board.squares[pos])){
            return 'W';
        }else if(islower(board.squares[pos])){
            return 'b';
        }
    }
    return false;
}

bool MoveGenerator::isSquareAttacked(int pos, char attacking_color, const Board& board){
    static constexpr std::array<int, 8> king_offsets = {1, 16, -1, -16, 15, 17, -15, -17};
    static constexpr std::array<int, 4> bishop_offsets = {15, 17, -15, -17};
    static constexpr std::array<int, 4> rook_offsets = {1, 16, -1, -16};
    static constexpr std::array<int, 2> pawn_offsets = {15, 17};
    static constexpr std::array<int, 8> knight_offsets = {14, 18, 31, 33, -14, -18, -31, -33};

    for (const int offset : bishop_offsets){
        int current_square = pos;
        while(true){
            current_square += offset;
            if (checkValidBounds(current_square)){
                char piece_at_square = board.squares[current_square];
                
                if (attacking_color == 'W' ? (piece_at_square == 'B' || piece_at_square == 'Q') : (piece_at_square == 'b' || piece_at_square == 'q')){ // enemy piece found
                    return true;
                } else if (piece_at_square != '.'){ // another piece which would block any attack
                    break;
                }
            }else{
                break;
            }
        }
    }

    for (const int offset : rook_offsets){
        int current_square = pos;
        while (true){
            current_square += offset;
            if (checkValidBounds(current_square)){
                char piece_at_square = board.squares[current_square];

                if (attacking_color == 'W' ? (piece_at_square == 'R' || piece_at_square == 'Q') : (piece_at_square == 'r' || piece_at_square == 'q')){
                    return true;
                } else if (piece_at_square != '.'){
                    break;
                }
            } else {
                break;
            }
        }
    }
    
    int direction = (attacking_color == 'W') ? 1 : -1;
    for (const int offset : pawn_offsets){
        int current_square = pos + offset * direction;

        if (checkValidBounds(current_square)){
            char piece_at_square = board.squares[current_square];
            char piece_at_square_color = getPieceColor(current_square, board);
            
            if ((piece_at_square == 'p' || piece_at_square == 'P') && attacking_color == piece_at_square_color){
                return true;
            }
        }
    }

    for (const int offset : knight_offsets){
        int current_square = pos + offset;
        if (checkValidBounds(current_square)){
            char piece_at_square = board.squares[current_square];
            char piece_at_square_color = getPieceColor(current_square, board);

            if ((piece_at_square == 'N' || piece_at_square == 'n') && attacking_color == piece_at_square_color){
                return true;
            }
        }
    }

    for (const int offset : king_offsets){
        int current_square = pos + offset;
        if (checkValidBounds(current_square)){
            char piece_at_square = board.squares[current_square];
            char piece_at_square_color = getPieceColor(current_square, board);
            if (piece_at_square_color == attacking_color && (piece_at_square == 'K' || piece_at_square == 'k')){
                return true;
            }
        }
    }
    return false;
}


void MoveGenerator::generateValidSlidingMoves(int pos, std::span<const int> offsets, const Board &board, std::array<Move, 256>& moves, int& move_count){
    for (const int offset : offsets){
        int move = pos;
        while (true) {
            move += offset;
            if (checkValidMove(pos, move, board)){
                moves[move_count++] = {pos, move};
                if (checkEnemy(board.squares[move], board.squares[pos])){ // If the piece is an enemy add the move then break out since we cant move past it
                    break;
                }
            }else {
                break;
            }
        }
    }
}

void MoveGenerator::generateValidHopMoves(int pos, std::span<const int> offsets, const Board &board, std::array<Move, 256>& moves, int& move_count){
    for (int offset : offsets){
        int move = pos + offset;
        if (checkValidMove(pos, move, board)){
            moves[move_count++] = {pos, move};
        }
    }
}

void MoveGenerator::generateCastlingMoves(int pos, const Board &board, std::array<Move, 256>& moves, int& move_count){
    char king_color = getPieceColor(pos, board);
    char attacking_color = (king_color == 'b') ? 'W' : 'b';

    if (king_color == 'b' && pos == 4 && board.squares[4] == 'k') {

        if (board.black_castle_right &&
            board.squares[7] == 'r' &&
            board.squares[5] == '.' &&
            board.squares[6] == '.' &&
            !isSquareAttacked(4, attacking_color, board) &&
            !isSquareAttacked(5, attacking_color, board) &&
            !isSquareAttacked(6, attacking_color, board)) {

            moves[move_count++] = {pos, 6};
        }

        if (board.black_castle_left &&
            board.squares[0] == 'r' &&
            board.squares[1] == '.' &&
            board.squares[2] == '.' &&
            board.squares[3] == '.' &&
            !isSquareAttacked(4, attacking_color, board) &&
            !isSquareAttacked(3, attacking_color, board) &&
            !isSquareAttacked(2, attacking_color, board)) {

            moves[move_count++] = {pos, 2};
        }
    }

    else if (king_color == 'W' && pos == 116 && board.squares[116] == 'K') {

        if (board.white_castle_right &&
            board.squares[119] == 'R' &&
            board.squares[117] == '.' &&
            board.squares[118] == '.' &&
            !isSquareAttacked(116, attacking_color, board) &&
            !isSquareAttacked(117, attacking_color, board) &&
            !isSquareAttacked(118, attacking_color, board)) {

            moves[move_count++] = {pos, 118};
        }

        if (board.white_castle_left &&
            board.squares[112] == 'R' &&
            board.squares[113] == '.' &&
            board.squares[114] == '.' &&
            board.squares[115] == '.' &&
            !isSquareAttacked(116, attacking_color, board) &&
            !isSquareAttacked(115, attacking_color, board) &&
            !isSquareAttacked(114, attacking_color, board)) {

            moves[move_count++] = {pos, 114};
        }
    }
}

void MoveGenerator::generatePseudoLegalMoves(int pos, char type, const Board &board, std::array<Move, 256>& moves, int& move_count){
    if (type == 'N' || type == 'n'){
        static constexpr std::array<int, 8> offsets = {
            14, 18, 31, 33,
            -14, -18, -31, -33
        };      
        generateValidHopMoves(pos, offsets, board, moves, move_count);
    }

    if (type == 'B' || type == 'b'){
        static constexpr std::array<int, 4> offsets = {
            15, 17, -15, -17
        };
        generateValidSlidingMoves(pos, offsets, board, moves, move_count);
    }
    if (type == 'R' || type == 'r'){
        static constexpr std::array<int, 4> offsets = {
            1, 16, -1, -16
        };
        generateValidSlidingMoves(pos, offsets, board, moves, move_count);
    }
    if (type == 'Q' || type == 'q'){
        static constexpr std::array<int, 8> offsets = {
            1, 16, -1, -16, 15, 17, -15, -17
        };
        generateValidSlidingMoves(pos, offsets, board, moves, move_count);
    }
    if (type == 'K' || type == 'k'){
        static constexpr std::array<int, 8> offsets = {
            1, 16, -1, -16, 15, 17, -15, -17
        };
        
        generateValidHopMoves(pos, offsets, board, moves, move_count);
        generateCastlingMoves(pos, board, moves, move_count);
    }
    if (type == 'P' || type == 'p'){
        auto addPawnMove = [&](int destination) {
            int promotion_row = (type == 'P') ? 0 : 7;

            if (destination / 16 == promotion_row) {
                const char* promotions = (type == 'P') ? "QRBN" : "qrbn";

                for (int i = 0; i < 4; i++) {
                    moves[move_count++] = {pos, destination, promotions[i]};
                }
            } else {
                moves[move_count++] = {pos, destination};
            }
        };

        static constexpr std::array<int, 2> attacking_offsets = {15, 17};
        int destination;
        int direction = (isupper(type)) ? -1 : 1; // works to determine color later
        int start_row = (direction == -1) ? 6 : 1;
        
        // Normal moves ahead
        destination = pos + 16 * direction;
        if (checkValidBounds(destination) && board.squares[destination] == '.'){
            addPawnMove(destination);
            destination = pos + 32 * direction;
            if (checkValidBounds(destination) && ((pos / 16 == start_row) && (board.squares[destination] == '.'))){
                addPawnMove(destination);
            }
        }
        // Captures
        for (const int &attack_offset : attacking_offsets){
            destination = pos + attack_offset * direction;
            if (checkValidBounds(destination) && ((islower(board.squares[destination]) && direction == -1) || (isupper(board.squares[destination]) && direction == 1))){
                addPawnMove(destination);
            } else if(checkValidBounds(destination) && board.en_passant_capture_square != -1 && board.en_passant_capture_square == destination){
                addPawnMove(destination);
            }
        }
    }
}

int MoveGenerator::perft(int depth, Board &board){
    if (depth == 0){
        return 1;
    }

    std::array<Move, 256> legal_moves;
    int nodes = 0;
    int move_count;
    generateLegalMoves(board, legal_moves, move_count);

    for (int i = 0; i < move_count; i++){
        MoveHistory history = simulateMove(legal_moves[i], board);
        nodes += perft(depth - 1, board);
        undoMove(history, board);
    }
    return nodes;
}

MoveHistory MoveGenerator::simulateMove(Move move, Board &board){
    char moved_piece = board.squares[move.from];
    char captured_piece = board.squares[move.to];
    int original_en_passant_square = board.en_passant_capture_square;
    std::array<bool, 4> original_castling_rights = {board.black_castle_left, board.black_castle_right, board.white_castle_left, board.white_castle_right};
    bool en_passanted = false;
    bool castle_move = false;

    if (move.to == board.en_passant_capture_square){
        if (moved_piece == 'p'){
            en_passanted = true;
            captured_piece = 'P';
            board.piece_count--;
        } else if (moved_piece == 'P'){
            en_passanted = true;
            captured_piece = 'p';
            board.piece_count--;
        }
    }

    if (captured_piece != '.'){
        board.piece_count--;
    }

    if ((moved_piece == 'k' || moved_piece == 'K') && (abs(move.to - move.from) == 2)){
        castle_move = true;
    }

    board.moveTo(move);

    return {move, en_passanted, castle_move, captured_piece, original_en_passant_square, original_castling_rights};
}

void MoveGenerator::undoMove(const MoveHistory &history, Board &board){
    char moved_piece = board.squares[history.move_made.to];
    board.squares[history.move_made.from] = moved_piece;
    board.en_passant_capture_square = history.original_en_passant_square;
    
    board.black_castle_left = history.original_castling_rights[0];
    board.black_castle_right = history.original_castling_rights[1];
    board.white_castle_left = history.original_castling_rights[2];
    board.white_castle_right = history.original_castling_rights[3];

    board.turn = (board.turn == 'W') ? 'b' : 'W';

    if (history.move_made.promotion != '.') {
        moved_piece = (history.move_made.to < 16) ? 'P' : 'p';
    }

    if (moved_piece == 'K') { // Bring back original king index.
        board.white_king_pos = history.move_made.from;
    } else if (moved_piece == 'k') {
        board.black_king_pos = history.move_made.from;
    }

    board.squares[history.move_made.from] = moved_piece;

    if (history.captured_piece != '.'){
        board.piece_count++;
    }

    if (history.en_passanted){
        board.squares[history.move_made.to] = '.';
        int captured_pawn_square = (moved_piece == 'P') ? (history.move_made.to + 16) : (history.move_made.to - 16);
        board.squares[captured_pawn_square] = history.captured_piece;
    } else {
        board.squares[history.move_made.to] = history.captured_piece;
    }

    if (history.castle_move) { // move the rooks back to the correct spot.
        switch (history.move_made.to) {
            case 6:   // Black kingside
                board.squares[5] = '.';
                board.squares[7] = 'r';
                break;
            case 2:   // Black queenside
                board.squares[3] = '.';
                board.squares[0] = 'r';
                break;
            case 118: // White kingside
                board.squares[117] = '.';
                board.squares[119] = 'R';
                break;
            case 114: // White queenside
                board.squares[115] = '.';
                board.squares[112] = 'R';
                break;
        }
    }
}

void MoveGenerator::generateLegalMoves(Board &board, std::array<Move, 256>& legal_moves, int& move_count){
    move_count = 0;
    char enemy_color = (board.turn == 'W') ? 'b' : 'W';

    for (int i = 0; i < 128; i++){
        if (i & 0x88){
            i += 7;
            continue;
        }

        if (board.squares[i] != '.' && getPieceColor(i, board) == board.turn){
            generatePseudoLegalMoves(i, board.squares[i], board, legal_moves, move_count);
        }
    }

    int write = 0;
    for (int read = 0; read < move_count; read++){
        MoveHistory history = simulateMove(legal_moves[read], board);
        int king_pos = (board.turn == 'b') ? board.white_king_pos : board.black_king_pos;
        if (!isSquareAttacked(king_pos, enemy_color, board)){
            legal_moves[write++] = legal_moves[read];
        }
        undoMove(history, board);
    }

    move_count = write;
}