import pygame, threading, queue
from renderer import Renderer
from game import Game
from engine_connection import ChessEngine

WIDTH = 800
HEIGHT = 800

pygame.display.set_icon(pygame.image.load('assets/chess_icon.ico'))
pygame.display.set_caption('Chess')
pygame.init()
pygame.font.init()

screen = pygame.display.set_mode((WIDTH, HEIGHT))
clock = pygame.time.Clock()

renderer = Renderer(screen, WIDTH, HEIGHT)

engine_enabled = False
engine = ChessEngine()

game = Game(screen, WIDTH, HEIGHT, engine_enabled, renderer, engine, engine.getturn())

running = True
game_over = False

engine_results = queue.Queue()
engine_thinking = False

def search():
    try:
        best_move = engine.engine_best_move(game.engine_depth)
        engine_results.put(best_move)
    except Exception as error:
        engine_results.put(error)

while running:
    clock.tick(60)
    screen.fill((0, 0, 0))

    if not engine_thinking:
        board = engine.get_board()


    if game.engine_enabled and game.turn != game.player_color and game_over == False and game.game_state == "Playing" and not engine_thinking:
        engine_thinking = True
        threading.Thread(
            target=search,
            daemon=True
        ).start()

    if not engine_results.empty():
        best_move = engine_results.get()
        engine_thinking = False

        if isinstance(best_move, Exception):
            print("Engine error:", best_move)
        else:
            engine.move_to(
                int(best_move[0]),
                int(best_move[1]),
                best_move[2]
            )

            game.turn = "b" if game.turn == "W" else "W"

            board = engine.get_board()

    # INPUT HANDLING
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

        elif event.type == pygame.MOUSEBUTTONDOWN and game.game_state == "Playing":
            if event.button == 1:
                if game_over:
                    if game.restart_rect.collidepoint(event.pos):
                        game.reset_game(engine)
                        game_over = False
                    elif game.menu_rect.collidepoint(event.pos):
                        game.reset_game(engine)
                        game.game_state = "Menu"
                        game_over = False

                if game.engine_enabled:
                    if game.turn == game.player_color:
                        game.get_clicked_piece(event.pos, engine)
                        if game.check_promotion():
                            renderer.draw(engine.get_board())
                            choice = game.handle_promote_screen()

                            if game.selected_piece == "p":
                                choice = choice.lower()

                            game.make_move(engine, choice)
                        else:
                            game.make_move(engine)
                else:
                    game.get_clicked_piece(event.pos, engine)

                    if game.check_promotion():
                        renderer.draw(engine.get_board())
                        choice = game.handle_promote_screen()

                        if game.selected_piece == "p":
                            choice = choice.lower()

                        game.make_move(engine, choice)
                    else:
                        game.make_move(engine)

        elif event.type == pygame.MOUSEBUTTONDOWN and game.game_state == "Menu":
            if game.play_rect.collidepoint(event.pos) and event.button == 1:
                game.game_state = "Playing"
            elif game.settings_rect.collidepoint(event.pos) and event.button == 1:
                game.game_state = "Settings"
            elif game.quit_rect.collidepoint(event.pos) and event.button == 1:
                running = False

        elif event.type == pygame.MOUSEBUTTONDOWN and game.game_state == "Settings":
            if game.engine_rect.collidepoint(event.pos) and event.button == 1:
                game.engine_enabled = True if game.engine_enabled == False else False
            elif game.engine_enabled:
                if game.depth_minus_rect.collidepoint(event.pos) and event.button == 1:
                    if game.engine_depth != 1:
                        game.engine_depth -= 1
                elif game.depth_plus_rect.collidepoint(event.pos) and event.button == 1:
                    if game.engine_depth != 7:
                        game.engine_depth += 1
                elif game.colour_settings_rect.collidepoint(event.pos) and event.button == 1:
                    game.player_color = "W" if game.player_color == "b" else "b"
            if game.back_rect.collidepoint(event.pos) and event.button == 1:
                game.game_state = "Menu"
            

    # Rendering section

    renderer.draw(board)

    if game.game_state == "Menu":
        game.display_menu()
    elif game.game_state == "Settings":
        game.display_settings()

    if not engine_thinking and game.game_state == "Playing" and not game_over:
        if game.check_gameend(board):
            game_over = True

    if game_over:
        game.display_gameend()


    pygame.display.flip()
   
pygame.quit()
