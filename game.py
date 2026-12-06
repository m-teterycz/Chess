import pygame, math

class Game:
    def __init__(self, screen, WIDTH, HEIGHT, engine_enabled, renderer, move_generator, turn):
        self.my_font = pygame.font.SysFont('Comic Sans MS', 30)
        self.screen = screen
        self.turn = turn
        self.WIDTH = WIDTH
        self.HEIGHT = HEIGHT
        self.engine_enabled = engine_enabled
        self.selected_piece = None
        self.renderer = renderer
        self.move_generator = move_generator
        self.square_length = min(WIDTH, HEIGHT) // 8
        self.possible_moves = []
        self.fullmove = self.halfmove = 0
        self.game_state = "Menu"
        self.engine_depth = 6
        self.player_color = "W"
        self.show_color_options = False

    def reset_square_colors(self):
        for square in self.renderer.squares:
            square.displayed_color = square.color

    def get_clicked_piece(self, mouse_pos, board):
        squares = board.get_board()

        self.col = math.floor(mouse_pos[0] / self.square_length)
        self.row = math.floor(mouse_pos[1] / self.square_length)
        self.click_pos = self.col + self.row * 8

        piece = squares[self.click_pos]

        if piece != "." and piece.isupper() == self.turn.isupper(): # Check if a piece is selected and its the players turn
            self.piece_pos = self.click_pos
            self.selected_piece = piece
            self.possible_moves = self.move_generator.generate_moves(self.piece_pos)

            
            self.reset_square_colors()
            for move in self.possible_moves:
                square = self.renderer.squares[move]
                square.displayed_color = square.highlighted_color

        elif piece == "." and self.click_pos not in self.possible_moves:
            self.reset_square_colors()
            self.selected_piece = None
            self.possible_moves = []

    def make_move(self, board, promotion='.'):
        if self.selected_piece is None:
            return False

        if self.click_pos not in self.possible_moves:
            return False

        if not board.move_to(self.piece_pos, self.click_pos, promotion):
            return False

        self.reset_square_colors()
        self.turn = "b" if self.turn == "W" else "W"

        self.selected_piece = None
        self.possible_moves = []

        return True

    def make_engine_move(self, piece, move, board):
        piece_count = len(board.pieces)
        board.make_move(piece, move, move, board.get_piece_pos(piece))
        if piece.piece_type == "P":
            if move[0] == 0 and piece.color == "W":
                self.promote(piece, "Q", board)
            elif move[0] == 7 and piece.color == "b":
                self.promote(piece, "Q", board)
            self.halfmove = 0
        elif piece_count != len(board.pieces):
            self.halfmove = 0
        else:
            self.halfmove += 1
        if self.turn == "b":
            self.fullmove += 1
        self.turn = "b" if self.turn == "W" else "W"

    def check_gameend(self, board):
        if self.check_checkmate(board):
            won = "Black" if self.turn == "W" else "White"
            self.winner_text_surface = self.my_font.render(
                f'Checkmate: {won} wins!', True, (255, 255, 255)
            )
            return True

        elif self.check_stalemate(board):
            self.winner_text_surface = self.my_font.render(
                'Stalemate', True, (255, 255, 255)
            )
            return True

        else:
            return False
        
    def display_gameend(self):
        overlay = pygame.Surface((self.WIDTH, self.HEIGHT))
        overlay.set_alpha(130)
        overlay.fill((0, 0, 0))
        self.screen.blit(overlay, (0, 0))

        rect = self.winner_text_surface.get_rect(
            center=(self.WIDTH // 2, self.HEIGHT // 2 - 55)
        )
        self.screen.blit(self.winner_text_surface, rect)

        self.restart_rect = pygame.Rect(
            self.WIDTH // 2 - 60,
            self.HEIGHT // 2,
            120, 40
        )

        pygame.draw.rect(self.screen, (180, 180, 180), self.restart_rect)

        button_text = self.my_font.render("Restart", True, (0, 0, 0))
        self.screen.blit(
            button_text,
            button_text.get_rect(center=self.restart_rect.center)
        )

        self.menu_rect = pygame.Rect(
            self.WIDTH // 2 - 60,
            self.HEIGHT // 2 + 50,
            120, 40
        )

        pygame.draw.rect(self.screen, (180, 180, 180), self.menu_rect)

        button_text = self.my_font.render("Menu", True, (0, 0, 0))
        self.screen.blit(
            button_text,
            button_text.get_rect(center=self.menu_rect.center)
        )

        return True

    def check_promotion(self):
        if self.selected_piece not in ("P", "p"):
            return False

        if self.click_pos not in self.possible_moves:
            return False

        row = self.click_pos // 8

        return ((self.selected_piece == "P" and row == 0) or (self.selected_piece == "p" and row == 7))

    def handle_promote_screen(self):
        queen_rect, rook_rect, bishop_rect, knight_rect = self.renderer.draw_promote_screen()

        pygame.display.flip()

        while True:
            for event in pygame.event.get():
                if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                    if queen_rect.collidepoint(event.pos):
                        return "Q"
                    elif rook_rect.collidepoint(event.pos):
                        return "R"
                    elif bishop_rect.collidepoint(event.pos):
                        return "B"
                    elif knight_rect.collidepoint(event.pos):
                        return "N"

    def check_special_rules(self):
        if self.halfmove == 150:
            return True
        elif self.halfmove == 100:
            print("Allow draw from either side.")

    def check_stalemate(self, board):
        moves = []
        if self.check_special_rules():
            return True
        if self.turn == "W":
            for i,square in enumerate(board):
                if square.isupper():
                    generated_moves = self.move_generator.generate_moves(i)
                    if generated_moves != []:
                        moves.append(generated_moves)

        elif self.turn == "b":
            for i,square in enumerate(board):
                if square.islower():
                    generated_moves = self.move_generator.generate_moves(i)
                    if generated_moves != []:
                        moves.append(generated_moves)

        if len(moves) == 0:
            return True
        return False

    def check_checkmate(self, board):
        attacking_color = "W" if self.turn == 'b' else "b"
        if self.check_stalemate(board):
            for i,square in enumerate(board):
                if square == "K" and self.turn.isupper():
                    if self.move_generator.checkAttackedSquare(i, attacking_color):
                        return True
                elif square == "k" and self.turn.islower():
                    if self.move_generator.checkAttackedSquare(i, attacking_color):
                        return True

        return False

    def reset_game(self, engine):
        engine.setboard("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")
        self.turn = "W"
        self.selected_piece = None
        self.possible_moves = []
        self.halfmove = self.fullmove = 0

    def display_menu(self):
        overlay = pygame.Surface((self.WIDTH, self.HEIGHT))
        overlay.set_alpha(130)
        overlay.fill((0, 0, 0))
        self.screen.blit(overlay, (0, 0))

        title_surface = self.my_font.render("Chess", True, (255, 255, 255))
        title_rect = title_surface.get_rect(
            center=(self.WIDTH // 2, self.HEIGHT // 2 - 120)
        )
        self.screen.blit(title_surface, title_rect)

        self.play_rect = pygame.Rect(
            self.WIDTH // 2 - 60, self.HEIGHT // 2 - 40, 120, 40
        )
        pygame.draw.rect(self.screen, (180, 180, 180), self.play_rect)

        button_text = self.my_font.render("Play", True, (0, 0, 0))
        self.screen.blit(button_text, button_text.get_rect(center=self.play_rect.center))

        self.quit_rect = pygame.Rect(
            self.WIDTH // 2 - 60, self.HEIGHT // 2 + 20, 120, 40
        )
        pygame.draw.rect(self.screen, (180, 180, 180), self.quit_rect)

        button_text = self.my_font.render("Quit", True, (0, 0, 0))
        self.screen.blit(button_text, button_text.get_rect(center=self.quit_rect.center))

        self.settings_rect = pygame.Rect(
            self.WIDTH // 2 - 60, self.HEIGHT // 2 + 20, 120, 40
        )
        pygame.draw.rect(self.screen, (180, 180, 180), self.settings_rect)

        button_text = self.my_font.render("Settings", True, (0, 0, 0))
        self.screen.blit(button_text, button_text.get_rect(center=self.settings_rect.center))

        self.quit_rect = pygame.Rect(
            self.WIDTH // 2 - 60, self.HEIGHT // 2 + 80, 120, 40
        )
        pygame.draw.rect(self.screen, (180, 180, 180), self.quit_rect)

        button_text = self.my_font.render("Quit", True, (0, 0, 0))
        self.screen.blit(button_text, button_text.get_rect(center=self.quit_rect.center))


    def display_settings(self):
        cx = self.WIDTH // 2
        cy = self.HEIGHT // 2

        overlay = pygame.Surface((self.WIDTH, self.HEIGHT))
        overlay.set_alpha(130)
        overlay.fill((0, 0, 0))
        self.screen.blit(overlay, (0, 0))

        title = self.my_font.render("Settings", True, (255, 255, 255))
        self.screen.blit(title, title.get_rect(center=(cx, cy - 230)))

        engine_text = self.my_font.render(
            f"Engine: {'On' if self.engine_enabled else 'Off'}",
            True, (255, 255, 255)
        )
        self.screen.blit(engine_text, engine_text.get_rect(
            center=(cx, cy - 150)
        ))

        self.engine_rect = pygame.Rect(cx - 60, cy - 120, 120, 40)
        pygame.draw.rect(self.screen, (180, 180, 180), self.engine_rect)

        toggle_text = self.my_font.render("Toggle", True, (0, 0, 0))
        self.screen.blit(toggle_text, toggle_text.get_rect(
            center=self.engine_rect.center
        ))

        self.depth_minus_rect = pygame.Rect(cx - 70, cy - 10, 50, 40)
        self.depth_plus_rect = pygame.Rect(cx + 20, cy - 10, 50, 40)

        if self.engine_enabled:
            depth_text = self.my_font.render(
                f"Engine depth: {self.engine_depth}",
                True, (255, 255, 255)
            )
            self.screen.blit(depth_text, depth_text.get_rect(
                center=(cx, cy - 40)
            ))

            for rect, symbol in [
                (self.depth_minus_rect, "-"),
                (self.depth_plus_rect, "+")
            ]:
                pygame.draw.rect(self.screen, (180, 180, 180), rect)
                text = self.my_font.render(symbol, True, (0, 0, 0))
                self.screen.blit(text, text.get_rect(center=rect.center))

            if self.engine_depth == 7:
                warning_font = pygame.font.SysFont("Comic Sans MS", 18)
                warning = warning_font.render(
                    "Warning: Depth 7 can be very slow!",
                    True, (255, 180, 100)
                )
                self.screen.blit(warning, warning.get_rect(
                    center=(cx, cy + 55)
                ))

            selected_colour = "White" if self.player_color == "W" else "Black"

            colour_text = self.my_font.render(
                f"Player colour: {selected_colour}",
                True, (255, 255, 255)
            )
            self.screen.blit(colour_text, colour_text.get_rect(
                center=(cx, cy + 125)
            ))

            self.colour_settings_rect = pygame.Rect(
                cx - 80, cy + 155, 160, 40
            )
            pygame.draw.rect(
                self.screen, (180, 180, 180), self.colour_settings_rect
            )

            text = self.my_font.render("Change", True, (0, 0, 0))
            self.screen.blit(text, text.get_rect(
                center=self.colour_settings_rect.center
            ))

            self.white_rect = pygame.Rect(cx - 130, cy + 210, 120, 40)
            self.black_rect = pygame.Rect(cx + 10, cy + 210, 120, 40)

            if self.show_color_options:
                pygame.draw.rect(self.screen, (180, 180, 180), self.white_rect)
                pygame.draw.rect(self.screen, (180, 180, 180), self.black_rect)

                for rect, label in [
                    (self.white_rect, "White"),
                    (self.black_rect, "Black")
                ]:
                    text = self.my_font.render(label, True, (0, 0, 0))
                    self.screen.blit(text, text.get_rect(center=rect.center))

        self.back_rect = pygame.Rect(cx - 60, cy + 285, 120, 40)
        pygame.draw.rect(self.screen, (180, 180, 180), self.back_rect)

        back_text = self.my_font.render("Back", True, (0, 0, 0))
        self.screen.blit(back_text, back_text.get_rect(
            center=self.back_rect.center
        ))