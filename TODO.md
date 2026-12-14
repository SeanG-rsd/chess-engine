# TODO

What's left to make a complete, playable game of chess, in the order to do it.

## 4. `make_move` / `unmake_move`
- [ ] Update the bitboards and the game state from step 1
- [ ] Keep an undo stack: captured piece, old castling rights, old en passant square, old halfmove clock

## 5. Legal move filtering
- [ ] Make each move, check with `attacks_to` whether your own king is attacked, then unmake it
- [ ] Add `in_check()` (falls out of the above)

## 6. Perft testing (before building anything more on top)
- [ ] Count the move tree to a fixed depth and compare with known numbers
  - Starting position, depths 1 to 5: 20 / 400 / 8,902 / 197,281 / 4,865,609
- [ ] Test "Kiwipete" and the other perft positions on chessprogramming.org (catches castling, en passant and promotion bugs)

## 7. Game-over detection
- [ ] Checkmate: no legal moves while in check
- [ ] Stalemate: no legal moves while not in check
- [ ] 50-move rule
- [ ] Threefold repetition (needs a position history; Zobrist hashing is the usual way)
- [ ] Insufficient material

## 8. A way to play
- [ ] Text loop: print the board with piece letters, read a move like `e2e4`, check it's in the legal list, play it
- [ ] Later: UCI support to use existing GUIs, or a custom GUI using `images/`

## After that: the bot
- [ ] Evaluation
- [ ] Alpha-beta search

---

## Things to watch in the current code
- **Two numbering systems:** square numbers run a8 = 0 to h1 = 63, but the bitboard bit for a square is `63 - sq`. `get_ray_attacks` already handles this. When turning bits into `Move` from/to values, pick one system and stick to it.
- **Board copied on every call:** `attacks_to` takes `Board` by value. Pass `const Board&` instead.
