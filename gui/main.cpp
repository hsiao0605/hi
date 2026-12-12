#include "Day.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

namespace {
const Color ink{34, 59, 52, 255}, paper{249, 246, 234, 255}, green{39, 92, 74, 255};
const char* labels[] = {"學業", "健康", "壓力", "社交"};
const char* title = "大學生存日記";
const char* weekday = "第 1 週   /   星期一";
const char* ready = "今天要怎麼過？";
const char* done = "今天的行動點已用完";
const char* rested = "睡了一覺，精神好多了。";
const char* sleepLabel = "睡覺休息";
const char* replay = "再玩這一天";
const char* cost = "消耗 1 點行動點";
const char* recommended = "健康最多 +15   /   壓力最多 -8";
Font font;
void label(const std::string& s, int x, int y, int size, Color color) {
    DrawTextEx(font, s.c_str(), {float(x),float(y)}, float(size), 1, color);
}
void panel(Rectangle rect, Color color) { DrawRectangleRounded(rect, .08f, 8, color); }

Font loadFont() {
    std::string corpus = "行動點剩餘金錢學業健康壓力社交本次變化";
    for (const char* s : {title,weekday,ready,done,rested,sleepLabel,replay,cost,recommended}) corpus += s;
    std::set<int> chars;
    for (int i=32; i<127; ++i) chars.insert(i);
    int count;
    int* values = LoadCodepoints(corpus.c_str(), &count);
    chars.insert(values, values+count);
    UnloadCodepoints(values);
    std::vector<int> glyphs(chars.begin(),chars.end());
    std::vector<std::string> paths;
    if (const char* custom = std::getenv("CAMPUS_FONT")) paths.emplace_back(custom);
    if (const char* home = std::getenv("HOME")) {
        paths.emplace_back(std::string(home) + "/.local/share/fonts/campus-msjh.ttf");
    }
    if (const char* root = std::getenv("WINDIR")) paths.emplace_back(std::string(root)+"/Fonts/msjh.ttc");
    paths.emplace_back("/mnt/c/Windows/Fonts/msjh.ttc");
    paths.emplace_back("/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc");
    for (const auto& path : paths) {
        if (!FileExists(path.c_str())) continue;
        Font candidate = LoadFontEx(path.c_str(), 48, glyphs.data(), int(glyphs.size()));
        if (candidate.texture.id && candidate.texture.id != GetFontDefault().texture.id) return candidate;
    }
    return {};
}
}
int main() {
    constexpr int designWidth = 900;
    constexpr int designHeight = 570;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(designWidth, designHeight, "Campus Survival | Student Diary");
    SetWindowMinSize(450, 285);
    font = loadFont();
    if (!font.texture.id) {
        TraceLog(LOG_ERROR, "Set CAMPUS_FONT to a Traditional Chinese TTF/TTC font.");
        CloseWindow();
        return 1;
    }
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);
    campus::Day day;
    std::string result;
    float displayedHealth = day.player.getHealth();
    while (!WindowShouldClose()) {
        const float width = static_cast<float>(GetScreenWidth());
        const float height = static_cast<float>(GetScreenHeight());
        if (width <= 0 || height <= 0) continue;

        Camera2D view{};
        view.zoom = std::min(width / designWidth, height / designHeight);
        view.offset = {
            (width - designWidth * view.zoom) * 0.5f,
            (height - designHeight * view.zoom) * 0.5f
        };

        Rectangle button{485, 405, 330, 58};
        bool hover = CheckCollisionPointRec(GetScreenToWorld2D(GetMousePosition(), view), button);
        bool finished = !day.player.getActionPoints();
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (finished) {
                day = campus::Day{};
                result.clear();
                displayedHealth = day.player.getHealth();
            } else {
                int health = day.player.getHealth(), stress = day.player.getStress();
                day.sleep();
                result = "健康 +" + std::to_string(day.player.getHealth()-health)
                       + "   /   壓力 -" + std::to_string(stress-day.player.getStress());
            }
        }
        finished = !day.player.getActionPoints();
        displayedHealth += (day.player.getHealth()-displayedHealth)*std::min(1.f, GetFrameTime()*12);
        BeginDrawing();
        ClearBackground(paper);
        BeginMode2D(view);
        DrawRectangle(0,0,900,10,green);
        label("CAMPUS SURVIVAL   /   STUDENT DIARY",45,36,17,green);
        label(title,42,65,48,ink);
        label(weekday,600,80,25,green);
        DrawLine(45,142,855,142,ink);
        panel({45,175,350,340}, {234,233,215,255});
        label("金錢  $"+std::to_string(day.player.getMoney()),70,197,24,ink);
        int stats[]{day.player.getAcademic(),day.player.getHealth(),day.player.getStress(),day.player.getSocial()};
        for(int i=0; i<4; ++i) {
            int y=252+60*i;
            label(labels[i],70,y,22,ink);
            label(std::to_string(stats[i]),315,y,22,ink);
            DrawRectangle(70,y+30,285,7,{208,210,194,255});
            DrawRectangle(70,y+30,int(2.85f*(i==1?displayedHealth:stats[i])),7,green);
        }
        panel({425,175,430,340}, {255,253,247,255});
        label("行動點剩餘  "+std::to_string(day.player.getActionPoints())+" / 3",465,203,22,green);
        label(finished?done:result.empty()?ready:rested,462,260,29,ink);
        label(result.empty()?recommended:result,465,323,21,green);
        panel(button,hover?ink:green);
        label(finished?replay:sleepLabel,582,419,26,WHITE);
        if (!finished) label(cost,577,477,16,green);
        EndMode2D();
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
}
