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
const char* weekdayNames[] = {"星期一", "星期二", "星期三", "星期四", "星期五"};
const char* nextDayLabel = "前往下一天";
const char* weekDone = "本週結束";
const char* quizNotice = "週三電子學小考";
const char* quizGoal = "考前學業達 60 即可及格";
const char* inviteTitle = "要吃宵夜嗎？我在樓下。";
const char* inviteDetail = "出門放鬆，或留下來準備小考";
const char* supperLabel = "走，吃宵夜";
const char* reviewLabel = "再看一章";
const char* supperCost = "宵夜 $80   /   複習免費";
const char* quizPass = "電子學小考及格！";
const char* quizMiss = "電子學小考差一點";
const char* quizScore = "應考學業";
const char* quizThreshold = "及格線";
const char* ready = "今天要怎麼過？";
const char* done = "今天的行動點已用完";
const char* rested = "睡了一覺，精神好多了。";
const char* sleepLabel = "睡覺休息";
const char* studyLabel = "讀書";
const char* studied = "讀完一章，收好筆記。";
const char* needRest = "健康不足，請先休息";
const char* replay = "再玩這一週";
const char* cost = "消耗 1 點行動點";
const char* recommended = "健康最多 +15   /   壓力最多 -8";
Font font;
void label(const std::string& s, int x, int y, int size, Color color) {
    DrawTextEx(font, s.c_str(), {float(x),float(y)}, float(size), 1, color);
}
void centeredLabel(const char* text, Rectangle bounds, float size, Color color) {
    constexpr float spacing = 1.0f;
    const Vector2 measured = MeasureTextEx(font, text, size, spacing);
    const Vector2 position = {
        bounds.x + (bounds.width - measured.x) * 0.5f,
        bounds.y + (bounds.height - measured.y) * 0.5f
    };
    DrawTextEx(font, text, position, size, spacing, color);
}

void panel(Rectangle rect, Color color) { DrawRectangleRounded(rect, .08f, 8, color); }

Font loadFont() {
    std::string corpus = "行動點剩餘金錢學業健康壓力社交本次變化";
    for (const char* name : weekdayNames) corpus += name;
    corpus += "第週";
    for (const char* text : {quizNotice, quizGoal, inviteTitle, inviteDetail,
                             supperLabel, reviewLabel, supperCost, quizPass,
                             quizMiss, quizScore, quizThreshold}) corpus += text;
    for (const char* s : {title,nextDayLabel,weekDone,ready,done,rested,sleepLabel,replay,cost,recommended,studyLabel,studied,needRest}) corpus += s;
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
    const char* lastAction = quizNotice;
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

        bool finished = !day.player.getActionPoints();
        bool invite = day.hasSupperInvite();
        Rectangle restButton{465, 405, finished && !invite ? 350.f : 165.f, 58};
        Rectangle studyButton{650, 405, 165, 58};
        Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), view);
        bool overRest = CheckCollisionPointRec(mouse, restButton);
        bool overStudy = CheckCollisionPointRec(mouse, studyButton);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (invite && (overRest || overStudy)) {
                if (day.resolveSupper(overRest)) {
                    const int score = day.player.getAcademic();
                    lastAction = score >= 60 ? quizPass : quizMiss;
                    result = std::string(quizScore) + " " + std::to_string(score)
                           + "   /   " + quizThreshold + " 60";
                }
            } else if (finished && overRest) {
                if (day.player.isWeekEnd()) {
                    day = campus::Day{};
                } else {
                    day.nextDay();
                }
                result.clear();
                lastAction = day.player.totalDay() == 0 ? quizNotice : ready;
                displayedHealth = day.player.getHealth();
            } else if (!finished && overRest) {
                const auto before = day.player.snapshot();
                day.sleep();
                lastAction = rested;
                result = "健康 +" + std::to_string(day.player.getHealth() - before.health)
                       + "   /   壓力 -" + std::to_string(before.stress - day.player.getStress());
            } else if (!finished && overStudy) {
                const auto before = day.player.snapshot();
                if (day.study()) {
                    lastAction = studied;
                    result = "學業 +" + std::to_string(day.player.getAcademic() - before.academic)
                           + " / 健康 -" + std::to_string(before.health - day.player.getHealth())
                           + " / 壓力 +" + std::to_string(day.player.getStress() - before.stress);
                }
            }
        }
        finished = !day.player.getActionPoints();
        invite = day.hasSupperInvite();
        displayedHealth += (day.player.getHealth()-displayedHealth)*std::min(1.f, GetFrameTime()*12);
        BeginDrawing();
        ClearBackground(paper);
        BeginMode2D(view);
        DrawRectangle(0,0,900,10,green);
        label("CAMPUS SURVIVAL   /   STUDENT DIARY",45,36,17,green);
        label(title,42,65,48,ink);
        const std::string date = "第 " + std::to_string(day.player.week())
                               + " 週   /   " + weekdayNames[day.player.day() - 1];
        label(date,600,80,25,green);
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
        const bool weekFinished = finished && day.player.isWeekEnd();
        label(invite ? inviteTitle : weekFinished ? weekDone : finished ? done : lastAction,462,260,29,ink);
        label(invite ? inviteDetail : result.empty()
                  ? (day.player.totalDay() == 0 ? quizGoal : "讀書 / 睡覺休息")
                  : result,465,323,21,green);
        restButton.width = finished && !invite ? 350.f : 165.f;
        panel(restButton, CheckCollisionPointRec(mouse, restButton) ? ink : green);
        const char* primaryLabel = sleepLabel;
        if (invite) primaryLabel = supperLabel;
        else if (finished) primaryLabel = weekFinished ? replay : nextDayLabel;
        centeredLabel(primaryLabel, restButton, 26, WHITE);
        if (!finished || invite) {
            const bool enabled = invite || day.canStudy();
            const Color studyColor = enabled ? (overStudy ? ink : green) : GRAY;
            panel(studyButton, studyColor);
            centeredLabel(invite ? reviewLabel : studyLabel, studyButton, 26, WHITE);
            const Rectangle hintArea{
                restButton.x,
                restButton.y + restButton.height + 4,
                studyButton.x + studyButton.width - restButton.x,
                38
            };
            centeredLabel(invite ? supperCost : enabled ? cost : needRest, hintArea, 22, ink);
        }
        EndMode2D();
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
}
