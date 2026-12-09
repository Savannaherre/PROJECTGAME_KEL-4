// ---- gerakkan ular lain ----
        for (size_t i = 0; i < en.size(); i++) {
            if (lv == 4 && tick % 3 == 0) break;   // level 4: ular lain sedikit lebih lambat
            Snake& e = en[i];
            int dxs[4] = {1, -1, 0, 0}, dys[4] = {0, 0, 1, -1};
            vector<Pt> options;
            for (int d = 0; d < 4; d++) {
                Pt dir{dxs[d], dys[d]};
                if (dir.x == -e.dir.x && dir.y == -e.dir.y) continue;
                Pt np{e.body.front().x + dir.x, e.body.front().y + dir.y};
                if (np.x < 0 || np.y < 0 || np.x >= W || np.y >= H || wallg[np.y][np.x]) continue;
                if (onSnake(pl, np)) continue;
                bool hit = false;
                for (auto& o : en) if (onSnake(o, np)) { hit = true; break; }
                if (hit) continue;
                options.push_back(dir);
            }
            if (options.empty()) {   // buntu -> muncul lagi di tempat lain
                vector<Snake> others;
                for (size_t j = 0; j < en.size(); j++) if (j != i) others.push_back(en[j]);
                en[i] = makeEnemy(pl, others);
                continue;
            }
            Pt pick;
            if (rnd(100) < 15) {
                pick = options[rnd((int)options.size())];
            } else {
                int bestD = 1 << 30;
                vector<Pt> best;
                for (Pt d : options) {
                    int dist = abs(e.body.front().x + d.x - food.x) + abs(e.body.front().y + d.y - food.y);
                    if (dist < bestD) { bestD = dist; best.clear(); }
                    if (dist == bestD) best.push_back(d);
                }
                pick = best[rnd((int)best.size())];
            }
            e.dir = pick;
            Pt np{e.body.front().x + pick.x, e.body.front().y + pick.y};
            e.body.push_front(np);
            if (np == food) {
                if (e.body.size() > 10) e.body.pop_back();
                food = spawnFood(pl, en);
            } else {
                e.body.pop_back();
            }
        }

        draw(lv, eaten, delay, pl, en, food);
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();
    bool c256 = COLORS >= 256;
    init_pair(P_YEL,  COLOR_BLACK, c256 ? 226 : COLOR_YELLOW);   // kuning
    init_pair(P_ORG,  COLOR_BLACK, c256 ? 208 : COLOR_YELLOW);   // oren
    init_pair(P_WALL, COLOR_WHITE, c256 ? 244 : COLOR_WHITE);    // tembok
    init_pair(P_FOOD, COLOR_WHITE, c256 ? 196 : COLOR_RED);      // makanan merah
    init_pair(P_E1,   COLOR_BLACK, c256 ? 40  : COLOR_GREEN);    // ular lain
    init_pair(P_E2,   COLOR_BLACK, c256 ? 51  : COLOR_CYAN);
    init_pair(P_E3,   COLOR_BLACK, c256 ? 135 : COLOR_MAGENTA);

    // layar judul
    erase();
    centerText(LINES / 2 - 4, "=== GAME ULAR ===");
    centerText(LINES / 2 - 2, "Gerak: panah / WASD   |   P: pause   |   Q: keluar");
    centerText(LINES / 2 - 1, "Makan kotak merah, jangan tabrak tembok & ular lain!");
    centerText(LINES / 2,     "Mati = ulang di level yang sama.");
    centerText(LINES / 2 + 2, "Tekan tombol apa saja untuk mulai");
    refresh();
    waitKey();

    for (int lv = 1; lv <= 5; lv++) {
        bool done = false;
        while (!done) {
            setupLevel(lv);
            if (!checkSize()) { endwin(); return 0; }

            erase();
            centerText(LINES / 2 - 1, "LEVEL " + to_string(lv));
            centerText(LINES / 2 + 1, "Target: " + to_string(TARGET[lv]) + " makanan");
            refresh();
            napms(1300);
            flushinp();

            int r = runRound(lv);
            if (r == 0) { endwin(); return 0; }
            if (r == 1) {
                done = true;
            } else {
                erase();
                centerText(LINES / 2 - 1, deathReason);
                centerText(LINES / 2 + 1, "Mengulang LEVEL " + to_string(lv) + " ...");
                refresh();
                napms(1500);
                flushinp();
            }
        }
        if (lv < 5) {
            erase();
            centerText(LINES / 2 - 1, "LEVEL " + to_string(lv) + " SELESAI!");
            centerText(LINES / 2 + 1, "Tekan tombol apa saja ke level " + to_string(lv + 1));
            refresh();
            waitKey();
        }
    }

    erase();
    centerText(LINES / 2 - 1, "SELAMAT! KAMU MENAMATKAN SEMUA LEVEL!");
    centerText(LINES / 2 + 1, "Tekan tombol apa saja untuk keluar");
    refresh();
    waitKey();
    endwin();
    return 0;
}
