#include "raylib.h"
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <functional>
#include <array>
#include <cmath>
using namespace std;

struct position
{
    int row;
    int col;
};

struct SearchResult
{
    bool found = false;
    int processedCells = 0;
    vector<position> path;
    int totalCost = -1;
    vector<position> visitOrder;
};

struct Node
{
    int cost;
    int row;
    int col;
};

struct CompareNode
{
    bool operator()(const Node& a, const Node& b) const
    {
        return a.cost > b.cost;
    }
};

struct AStarNode
{
    int f; // g + h
    int g; // Cost from start
    int row;
    int col;
};

struct CompareAStarNode
{
    bool operator()(const AStarNode& a, const AStarNode& b) const
    {
        if (a.f != b.f)
            return a.f > b.f;
        return a.g > b.g;
    }
};

position findPositions(const vector<string>& grid, char target)
{
    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
        for (int c = 0; c < static_cast<int>(grid[r].size()); ++c)
            if (grid[r][c] == target)
                return {r, c};
    return {-1, -1};
}

bool isValidCell(const vector<string>& grid, position p)
{
    return p.row >= 0 && p.row < static_cast<int>(grid.size()) &&
           p.col >= 0 && p.col < static_cast<int>(grid[p.row].size()) &&
           grid[p.row][p.col] != '#';
}

vector<position> getNeighbors(const vector<string>& grid, position p)
{
    vector<position> neighbors;
    position directions[] = {
        {p.row - 1, p.col}, {p.row + 1, p.col},
        {p.row, p.col - 1}, {p.row, p.col + 1}
    };
    for (position next : directions)
        if (isValidCell(grid, next))
            neighbors.push_back(next);
    return neighbors;
}

int getCellCost(const vector<string>& grid, position p)
{
    char cell = grid[p.row][p.col];
    if (cell >= '1' && cell <= '9')
        return cell - '0';
    return 1;
}

int getPathCost(const vector<string>& grid, const vector<position>& path)
{
    int totalCost = 0;
    for (size_t i = 1; i < path.size(); ++i)
        totalCost += getCellCost(grid, path[i]);
    return totalCost;
}

vector<position> reconstructPath(
    const vector<vector<position>>& parent, position end)
{
    vector<position> path;
    position step = end;
    while (step.row != -1 && step.col != -1)
    {
        path.push_back(step);
        step = parent[step.row][step.col];
    }
    reverse(path.begin(), path.end());
    return path;
}

SearchResult bfs(const vector<string>& grid, position start, position end)
{
    SearchResult result;
    if (!isValidCell(grid, start) || !isValidCell(grid, end))
        return result;

    queue<position> q;
    vector<vector<bool>> visited(
        grid.size(), vector<bool>(grid[0].size(), false));
    vector<vector<position>> parent(
        grid.size(), vector<position>(grid[0].size(), {-1, -1}));

    q.push(start);
    visited[start.row][start.col] = true;

    while (!q.empty())
    {
        position current = q.front();
        q.pop();
        ++result.processedCells;
        result.visitOrder.push_back(current);

        if (current.row == end.row && current.col == end.col)
        {
            result.found = true;
            result.path = reconstructPath(parent, end);
            result.totalCost = getPathCost(grid, result.path);
            return result;
        }

        for (const position& neighbor : getNeighbors(grid, current))
        {
            if (!visited[neighbor.row][neighbor.col])
            {
                visited[neighbor.row][neighbor.col] = true;
                parent[neighbor.row][neighbor.col] = current;
                q.push(neighbor);
            }
        }
    }
    return result;
}

SearchResult dfs(const vector<string>& grid, position start, position end)
{
    SearchResult result;
    if (!isValidCell(grid, start) || !isValidCell(grid, end))
        return result;

    stack<position> s;
    vector<vector<bool>> visited(
        grid.size(), vector<bool>(grid[0].size(), false));
    vector<vector<position>> parent(
        grid.size(), vector<position>(grid[0].size(), {-1, -1}));

    s.push(start);
    visited[start.row][start.col] = true;

    while (!s.empty())
    {
        position current = s.top();
        s.pop();
        ++result.processedCells;
        result.visitOrder.push_back(current);

        if (current.row == end.row && current.col == end.col)
        {
            result.found = true;
            result.path = reconstructPath(parent, end);
            result.totalCost = getPathCost(grid, result.path);
            return result;
        }

        for (const position& neighbor : getNeighbors(grid, current))
        {
            if (!visited[neighbor.row][neighbor.col])
            {
                visited[neighbor.row][neighbor.col] = true;
                parent[neighbor.row][neighbor.col] = current;
                s.push(neighbor);
            }
        }
    }
    return result;
}

SearchResult dijkstra(const vector<string>& grid, position start, position end)
{
    SearchResult result;
    if (!isValidCell(grid, start) || !isValidCell(grid, end))
        return result;

    priority_queue<Node, vector<Node>, CompareNode> pq;
    vector<vector<int>> dist(
        grid.size(), vector<int>(grid[0].size(), INT_MAX));
    vector<vector<position>> parent(
        grid.size(), vector<position>(grid[0].size(), {-1, -1}));

    dist[start.row][start.col] = 0;
    pq.push({0, start.row, start.col});

    while (!pq.empty())
    {
        Node current = pq.top();
        pq.pop();
        if (current.cost != dist[current.row][current.col])
            continue;

        ++result.processedCells;
        position currentPos = {current.row, current.col};
        result.visitOrder.push_back(currentPos);
        if (current.row == end.row && current.col == end.col)
        {
            result.found = true;
            result.path = reconstructPath(parent, end);
            result.totalCost = current.cost;
            return result;
        }

        for (const position& neighbor : getNeighbors(grid, currentPos))
        {
            int newCost = current.cost + getCellCost(grid, neighbor);
            if (newCost < dist[neighbor.row][neighbor.col])
            {
                dist[neighbor.row][neighbor.col] = newCost;
                parent[neighbor.row][neighbor.col] = currentPos;
                pq.push({newCost, neighbor.row, neighbor.col});
            }
        }
    }
    return result;
}

int manhattanDistance(position a, position b)
{
    return abs(a.row - b.row) + abs(a.col - b.col);
}

SearchResult aStar(const vector<string>& grid, position start, position end)
{
    SearchResult result;
    if (!isValidCell(grid, start) || !isValidCell(grid, end))
        return result;

    priority_queue<AStarNode, vector<AStarNode>, CompareAStarNode> pq;
    vector<vector<int>> gScore(
        grid.size(), vector<int>(grid[0].size(), INT_MAX));
    vector<vector<position>> parent(
        grid.size(), vector<position>(grid[0].size(), {-1, -1}));

    gScore[start.row][start.col] = 0;
    pq.push({manhattanDistance(start, end), 0, start.row, start.col});

    while (!pq.empty())
    {
        AStarNode current = pq.top();
        pq.pop();
        if (current.g != gScore[current.row][current.col])
            continue;

        ++result.processedCells;
        position currentPos = {current.row, current.col};
        result.visitOrder.push_back(currentPos);
        if (current.row == end.row && current.col == end.col)
        {
            result.found = true;
            result.path = reconstructPath(parent, end);
            result.totalCost = current.g;
            return result;
        }

        for (const position& neighbor : getNeighbors(grid, currentPos))
        {
            int newG = current.g + getCellCost(grid, neighbor);
            if (newG < gScore[neighbor.row][neighbor.col])
            {
                gScore[neighbor.row][neighbor.col] = newG;
                parent[neighbor.row][neighbor.col] = currentPos;
                int h = manhattanDistance(neighbor, end);
                pq.push({newG + h, newG, neighbor.row, neighbor.col});
            }
        }
    }
    return result;
}

// -----------------------------------------------------------------------------
// Pathfinding Visualizer | Modern raylib dashboard
// Algorithms are deliberately independent of the drawing code above.
// -----------------------------------------------------------------------------

static constexpr int SW = 1320;
static constexpr int SH = 830;
static constexpr int CELL = 48;

static const Rectangle MAZE_PANEL = {32, 122, 774, 612};
static const Rectangle INFO_PANEL = {824, 122, 464, 612};
static const Rectangle LIVE_TAB = {846, 340, 197, 40};
static const Rectangle COMPARE_TAB = {1050, 340, 216, 40};
static const Rectangle RESET_BUTTON = {500, 154, 84, 33};
static const Rectangle DEMO_BUTTON = {592, 154, 187, 33};
static const Rectangle PAUSE_BUTTON = {846, 687, 136, 32};
static const Rectangle MINUS_BUTTON = {1114, 687, 32, 32};
static const Rectangle PLUS_BUTTON = {1232, 687, 32, 32};

static const Color C_BG = {12, 18, 30, 255};
static const Color C_TOP = {17, 25, 40, 255};
static const Color C_PANEL = {21, 31, 48, 255};
static const Color C_TILE = {29, 42, 62, 255};
static const Color C_HOVER = {39, 56, 79, 255};
static const Color C_BORDER = {51, 68, 92, 255};
static const Color C_WHITE = {239, 245, 253, 255};
static const Color C_MUTED = {147, 166, 188, 255};
static const Color C_TEAL = {72, 217, 188, 255};
static const Color C_BLUE = {88, 157, 249, 255};
static const Color C_AMBER = {248, 191, 91, 255};
static const Color C_PURPLE = {178, 130, 242, 255};
static const Color C_WALL = {65, 82, 108, 255};
static const Color C_FLOOR = {215, 228, 240, 255};
static const Color C_START = {32, 176, 121, 255};
static const Color C_GOAL = {234, 99, 112, 255};
static const Color C_VISIT = {85, 139, 217, 255};
static const Color C_PATH = {49, 209, 203, 255};

static const Color ALG_COLORS[4] = {C_BLUE, C_PURPLE, C_AMBER, C_TEAL};

vector<string> originalMaze()
{
    return {
        "############", "#S...#.....#", "#.##.#.###.#", "#....#.....#",
        "###.###.##.#", "#...#......#", "#.#...####E#", "############"
    };
}

// A readable, larger weighted example than the original three-cell test.
vector<string> weightedMaze()
{
    return {
        "############", "#S99999999E#", "#..........#", "#..##..##..#",
        "#..#....#..#", "#......#...#", "#..###.....#", "############"
    };
}

const char* algorithmName(int i)
{
    static const char* names[4] = {"BFS", "DFS", "Dijkstra", "A*"};
    return i >= 0 && i < 4 ? names[i] : "None";
}

SearchResult solve(const vector<string>& grid, int i)
{
    position s = findPositions(grid, 'S');
    position e = findPositions(grid, 'E');
    switch (i)
    {
        case 0: return bfs(grid, s, e);
        case 1: return dfs(grid, s, e);
        case 2: return dijkstra(grid, s, e);
        case 3: return aStar(grid, s, e);
        default: return {};
    }
}

bool inside(Rectangle rect, Vector2 mouse)
{
    return CheckCollisionPointRec(mouse, rect);
}

bool clicked(Rectangle rect)
{
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
           inside(rect, GetMousePosition());
}

Rectangle algoButton(int index)
{
    int col = index % 2;
    int row = index / 2;
    return {846.0f + col * 210.0f, 203.0f + row * 59.0f, 200.0f, 50.0f};
}

void rounded(Rectangle rect, Color fill, Color edge = C_BORDER, float radius = 0.16f)
{
    DrawRectangleRounded(rect, radius, 8, fill);
    DrawRectangleLinesEx(rect, 1.0f, edge);
}

void drawButton(Rectangle rect, const char* label, bool active = false,
                Color accent = C_TEAL, int size = 17)
{
    bool hover = inside(rect, GetMousePosition());
    Color bg = active ? C_HOVER : hover ? C_TILE : C_PANEL;
    rounded(rect, bg, active ? accent : C_BORDER);
    int textWidth = MeasureText(label, size);
    DrawText(label, static_cast<int>(rect.x + (rect.width - textWidth)/2),
             static_cast<int>(rect.y + (rect.height - size)/2 - 1),
             size, active ? C_WHITE : C_MUTED);
}

// The same board geometry is used for both drawing and mouse hit-testing.
Rectangle boardRectangle(const vector<string>& grid)
{
    if (grid.empty()) return {0, 0, 0, 0};
    float w = static_cast<float>(grid[0].size() * CELL);
    float h = static_cast<float>(grid.size() * CELL);
    return {MAZE_PANEL.x + (MAZE_PANEL.width - w) / 2.0f,
            MAZE_PANEL.y + 105.0f + (423.0f - h) / 2.0f, w, h};
}

// If a map is edited, clear all old search outputs before drawing it again.
void invalidate(SearchResult& selected, array<SearchResult, 4>& all,
                bool& ready, int& index, float& progress)
{
    selected = {};
    all = {};
    ready = false;
    index = -1;
    progress = 0.0f;
}

// Returns true only when a modifiable tile was actually changed.
bool editMaze(vector<string>& grid, bool left, bool right)
{
    if ((!left && !right) || grid.empty()) return false;
    Vector2 mouse = GetMousePosition();
    Rectangle board = boardRectangle(grid);
    if (!inside(board, mouse)) return false;

    int c = static_cast<int>((mouse.x - board.x) / CELL);
    int r = static_cast<int>((mouse.y - board.y) / CELL);
    if (r < 0 || c < 0 || r >= static_cast<int>(grid.size()) ||
        c >= static_cast<int>(grid[r].size())) return false;

    char& tile = grid[r][c];
    if (tile == 'S' || tile == 'E') return false;

    if (left)
        tile = tile == '#' ? '.' : '#';
    else if (right && tile != '#')
        tile = tile >= '2' && tile <= '8' ? static_cast<char>(tile + 1) :
               tile == '9' ? '.' : '2';
    else return false;
    return true;
}

// Draw paths as connected segments and individual visited cells.
void drawBoard(const vector<string>& grid, const SearchResult& selected,
               int shownVisits, int shownPath)
{
    Rectangle board = boardRectangle(grid);
    DrawRectangleRounded({board.x - 8, board.y - 8, board.width + 16, board.height + 16},
                         0.035f, 7, C_BG);

    vector<vector<unsigned char>> state(grid.size());
    for (size_t r = 0; r < grid.size(); ++r)
        state[r].resize(grid[r].size(), 0);

    for (int i = 0; i < shownVisits && i < static_cast<int>(selected.visitOrder.size()); ++i)
    {
        position p = selected.visitOrder[i];
        if (p.row >= 0 && p.row < static_cast<int>(state.size()) &&
            p.col >= 0 && p.col < static_cast<int>(state[p.row].size()))
            state[p.row][p.col] = 1;
    }
    for (int i = 0; i < shownPath && i < static_cast<int>(selected.path.size()); ++i)
    {
        position p = selected.path[i];
        if (p.row >= 0 && p.row < static_cast<int>(state.size()) &&
            p.col >= 0 && p.col < static_cast<int>(state[p.row].size()))
            state[p.row][p.col] = 2;
    }

    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
    {
        for (int c = 0; c < static_cast<int>(grid[r].size()); ++c)
        {
            char tile = grid[r][c];
            Color fill = tile == '#' ? C_WALL : C_FLOOR;
            if (tile >= '2' && tile <= '9') fill = C_AMBER;
            if (state[r][c] == 1 && tile != '#') fill = C_VISIT;
            if (state[r][c] == 2 && tile != '#') fill = C_PATH;
            if (tile == 'S') fill = C_START;
            if (tile == 'E') fill = C_GOAL;

            Rectangle cell = {board.x + c * CELL + 2,
                              board.y + r * CELL + 2,
                              CELL - 4.0f, CELL - 4.0f};
            DrawRectangleRounded(cell, 0.12f, 5, fill);
            if (tile == 'S' || tile == 'E' || (tile >= '2' && tile <= '9'))
            {
                char str[2] = {tile, '\0'};
                Color ink = tile >= '2' && tile <= '9' ? C_BG : C_WHITE;
                int width = MeasureText(str, 22);
                DrawText(str, static_cast<int>(cell.x + (cell.width - width) / 2),
                         static_cast<int>(cell.y + 10), 22, ink);
            }
        }
    }

    // A thin line visually connects the revealed portion of the final route.
    for (int i = 1; i < shownPath && i < static_cast<int>(selected.path.size()); ++i)
    {
        position a = selected.path[i - 1];
        position b = selected.path[i];
        Vector2 x = {board.x + a.col * CELL + CELL / 2.0f,
                     board.y + a.row * CELL + CELL / 2.0f};
        Vector2 y = {board.x + b.col * CELL + CELL / 2.0f,
                     board.y + b.row * CELL + CELL / 2.0f};
        DrawLineEx(x, y, 5.0f, {10, 91, 111, 230});
    }
    // Keep start and end labels readable above the route line.
    for (char special : {'S', 'E'})
    {
        position p = findPositions(grid, special);
        if (p.row < 0) continue;
        Rectangle cell = {board.x + p.col * CELL + 2, board.y + p.row * CELL + 2,
                          CELL - 4.0f, CELL - 4.0f};
        DrawRectangleRounded(cell, 0.12f, 5, special == 'S' ? C_START : C_GOAL);
        char label[2] = {special, '\0'};
        DrawText(label, static_cast<int>(cell.x + (cell.width - MeasureText(label, 22))/2),
                 static_cast<int>(cell.y + 10), 22, C_WHITE);
    }
}

void legendItem(int x, int y, Color swatch, const char* label)
{
    DrawRectangleRounded({static_cast<float>(x), static_cast<float>(y), 14, 14},
                         0.25f, 5, swatch);
    DrawText(label, x + 20, y - 1, 16, C_MUTED);
}

void drawMazePanel(const vector<string>& grid, const SearchResult& selected,
                   int shownVisits, int shownPath, bool demo, bool paused,
                   int active)
{
    rounded(MAZE_PANEL, C_PANEL);
    DrawText("MAP EDITOR", 56, 154, 22, C_WHITE);
    DrawText("Click a tile to edit the maze", 56, 182, 16, C_MUTED);
    drawButton(RESET_BUTTON, "RESET", false, C_TEAL, 15);
    drawButton(DEMO_BUTTON, demo ? "DEFAULT MAP" : "WEIGHTED MAP", demo,
               C_AMBER, 15);

    drawBoard(grid, selected, shownVisits, shownPath);

    const int legendY = 679;
    legendItem(59, legendY, C_WALL, "Wall");
    legendItem(160, legendY, C_FLOOR, "Free");
    legendItem(258, legendY, C_START, "Start");
    legendItem(357, legendY, C_GOAL, "Goal");
    legendItem(463, legendY, C_VISIT, "Visited");
    legendItem(592, legendY, C_PATH, "Path");
    legendItem(699, legendY, C_AMBER, "Cost");

    if (active >= 0)
    {
        const char* status = paused ? "PAUSED" :
            (shownVisits >= static_cast<int>(selected.visitOrder.size()) &&
             (!selected.found || shownPath >= static_cast<int>(selected.path.size())))
                ? "COMPLETE" : "RUNNING";
        DrawText(status, 683, 189, 15, paused ? C_AMBER : C_TEAL);
    }
}

void drawHeader()
{
    DrawRectangle(0, 0, SW, 96, C_TOP);
    DrawRectangleRounded({32, 27, 43, 43}, 0.19f, 7, C_TILE);
    DrawRectangle(42, 38, 10, 10, C_TEAL);
    DrawRectangle(56, 38, 10, 10, C_BLUE);
    DrawRectangle(42, 52, 10, 10, C_PURPLE);
    DrawRectangle(56, 52, 10, 10, C_AMBER);
    DrawText("PATHFINDING", 91, 21, 29, C_WHITE);
    DrawText("VISUALIZER", 91, 52, 19, C_TEAL);
    DrawText("BFS  /  DFS  /  DIJKSTRA  /  A*", 540, 41, 20, C_MUTED);
    rounded({1154, 27, 133, 42}, C_TILE, C_BORDER);
    DrawCircle(1172, 48, 5, C_TEAL);
    DrawText("C++ / raylib", 1185, 39, 16, C_WHITE);
}

void drawAlgorithmMenu(int active)
{
    DrawText("ALGORITHMS", 846, 152, 22, C_WHITE);
    DrawText("Choose a route solver", 846, 178, 16, C_MUTED);
    for (int i = 0; i < 4; ++i)
    {
        Rectangle box = algoButton(i);
        bool on = active == i;
        bool hover = inside(box, GetMousePosition());
        rounded(box, on ? C_HOVER : hover ? C_TILE : C_PANEL,
                on ? ALG_COLORS[i] : C_BORDER);
        DrawRectangleRounded({box.x + 12, box.y + 15, 18, 18}, 0.25f, 5,
                             ALG_COLORS[i]);
        DrawText(TextFormat("%d", i + 1), static_cast<int>(box.x + 17),
                 static_cast<int>(box.y + 17), 13, C_BG);
        DrawText(algorithmName(i), static_cast<int>(box.x + 41),
                 static_cast<int>(box.y + 15), 19, on ? C_WHITE : C_MUTED);
    }
}

void drawLiveResults(int active, const SearchResult& selected,
                     int shownVisits, int shownPath)
{
    DrawText("LIVE RESULTS", 846, 401, 20, C_WHITE);
    if (active < 0)
    {
        DrawText("Select an algorithm above", 848, 463, 20, C_MUTED);
        DrawText("or press keys 1, 2, 3, 4.", 848, 493, 17, C_MUTED);
        return;
    }

    int count = static_cast<int>(selected.visitOrder.size());
    int paths = selected.found ? static_cast<int>(selected.path.size()) : 0;
    bool done = shownVisits >= count && shownPath >= paths;
    DrawText(TextFormat("%s  /  %s", algorithmName(active),
                        done ? (selected.found ? "GOAL FOUND" : "NO ROUTE") : "SEARCHING"),
             846, 437, 18, ALG_COLORS[active]);

    Rectangle visitedCard = {846, 474, 201, 88};
    Rectangle movesCard = {1056, 474, 210, 88};
    rounded(visitedCard, C_TILE);
    rounded(movesCard, C_TILE);
    DrawText("EXPLORED", 862, 488, 14, C_MUTED);
    DrawText(TextFormat("%d", shownVisits), 862, 511, 31, C_WHITE);
    DrawText("MOVES", 1071, 488, 14, C_MUTED);
    DrawText(done && selected.found ?
             TextFormat("%d", static_cast<int>(selected.path.size()) - 1) : "--",
             1071, 511, 31, C_WHITE);

    rounded({846, 572, 420, 55}, C_TILE);
    DrawText("TOTAL ROUTE COST", 860, 589, 16, C_MUTED);
    DrawText(done && selected.found ? TextFormat("%d", selected.totalCost) : "--",
             1212, 584, 26, C_TEAL);
    DrawText("ANIMATION", 846, 638, 15, C_MUTED);
    DrawText(TextFormat("%d / %d steps", shownVisits + shownPath, count + paths),
             1108, 638, 15, C_MUTED);
    DrawRectangleRounded({846, 662, 420, 7}, 0.5f, 5, C_TILE);
    float progress = (count + paths) ?
        (shownVisits + shownPath) * 1.0f / (count + paths) : 0.0f;
    if (progress > 0.001f)
        DrawRectangleRounded({846, 662, 420.0f * progress, 7}, 0.5f, 5,
                             ALG_COLORS[active]);
}

void drawComparison(const array<SearchResult, 4>& results, bool ready,
                    int selected)
{
    DrawText("ALGORITHM COMPARISON", 846, 398, 19, C_WHITE);
    if (!ready)
    {
        DrawText("Calculating comparisons...", 846, 459, 18, C_MUTED);
        return;
    }

    DrawText("ALGORITHM", 857, 433, 14, C_MUTED);
    DrawText("VISITED", 1038, 433, 14, C_MUTED);
    DrawText("MOVES", 1123, 433, 14, C_MUTED);
    DrawText("COST", 1210, 433, 14, C_MUTED);

    int minimumCost = INT_MAX;
    int maxVisits = 1;
    for (const auto& r : results)
    {
        if (r.found) minimumCost = min(minimumCost, r.totalCost);
        maxVisits = max(maxVisits, r.processedCells);
    }

    for (int i = 0; i < 4; ++i)
    {
        int y = 455 + i * 49;
        const SearchResult& r = results[i];
        rounded({846.0f, static_cast<float>(y), 420.0f, 43.0f},
                selected == i ? C_HOVER : C_TILE,
                selected == i ? ALG_COLORS[i] : C_BORDER);
        DrawRectangleRounded({858.0f, static_cast<float>(y+10), 8.0f, 22.0f},
                             0.35f, 5, ALG_COLORS[i]);
        DrawText(algorithmName(i), 875, y + 8, 18, C_WHITE);
        DrawText(TextFormat("%d", r.processedCells), 1040, y + 7, 18, C_WHITE);
        DrawText(r.found ? TextFormat("%d", static_cast<int>(r.path.size()) - 1) : "--",
                 1131, y + 7, 18, C_WHITE);
        DrawText(r.found ? TextFormat("%d", r.totalCost) : "--",
                 1217, y + 7, 18,
                 r.found && r.totalCost == minimumCost ? C_TEAL : C_WHITE);
        DrawRectangle(876, y + 34, 144, 3, C_BORDER);
        float ratio = static_cast<float>(r.processedCells) / maxVisits;
        DrawRectangle(876, y + 34, static_cast<int>(144 * ratio), 3,
                      ALG_COLORS[i]);
    }
    if (minimumCost != INT_MAX)
    {
        DrawText("BEST ROUTE COST", 850, 663, 15, C_MUTED);
        DrawText(TextFormat("%d", minimumCost), 1218, 655, 26, C_TEAL);
    }
    else
        DrawText("NO PATH EXISTS", 850, 659, 17, C_GOAL);
}

void drawSidebar(int active, const SearchResult& selected,
                 const array<SearchResult, 4>& comparison,
                 bool compareReady, bool compareMode,
                 int shownVisits, int shownPath,
                 float speed, bool paused)
{
    rounded(INFO_PANEL, C_PANEL);
    drawAlgorithmMenu(active);
    DrawLine(846, 325, 1266, 325, C_BORDER);
    drawButton(LIVE_TAB, "LIVE VIEW", !compareMode, C_TEAL, 17);
    drawButton(COMPARE_TAB, "COMPARE ALL", compareMode, C_BLUE, 17);
    if (compareMode)
        drawComparison(comparison, compareReady, active);
    else
        drawLiveResults(active, selected, shownVisits, shownPath);

    drawButton(PAUSE_BUTTON, paused ? "RESUME" : "PAUSE", paused, C_AMBER, 15);
    DrawText("SPEED", 1000, 695, 15, C_MUTED);
    drawButton(MINUS_BUTTON, "-", false, C_TEAL, 18);
    DrawText(TextFormat("%.0f/s", speed), 1155, 695, 17, C_WHITE);
    drawButton(PLUS_BUTTON, "+", false, C_TEAL, 18);
}

void drawFooter()
{
    DrawLine(32, 752, 1288, 752, C_BORDER);
    DrawText("LEFT CLICK   Wall", 38, 770, 16, C_MUTED);
    DrawText("RIGHT CLICK   Cost", 213, 770, 16, C_MUTED);
    DrawText("1-4   Algorithm", 410, 770, 16, C_MUTED);
    DrawText("TAB   Compare", 584, 770, 16, C_MUTED);
    DrawText("SPACE   Pause", 757, 770, 16, C_MUTED);
    DrawText("T   Map", 916, 770, 16, C_MUTED);
    DrawText("R   Reset", 1028, 770, 16, C_MUTED);
    DrawText("C   Clear", 1162, 770, 16, C_MUTED);
    DrawText("Click an algorithm or COMPARE ALL to run. The cheapest path is highlighted.",
             38, 802, 14, C_MUTED);
}

int main()
{
    vector<string> grid = originalMaze();
    bool demoMode = false;
    bool compareMode = false;
    bool compareReady = false;
    int selectedIndex = -1;
    SearchResult selected;
    array<SearchResult, 4> comparison = {};
    float playback = 0.0f;
    float cellsPerSecond = 24.0f;
    bool paused = false;

    InitWindow(SW, SH, "Pathfinding Visualizer | Interactive Dashboard");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        int runIndex = -1;
        if (IsKeyPressed(KEY_ONE)) runIndex = 0;
        if (IsKeyPressed(KEY_TWO)) runIndex = 1;
        if (IsKeyPressed(KEY_THREE)) runIndex = 2;
        if (IsKeyPressed(KEY_FOUR)) runIndex = 3;
        for (int i = 0; i < 4; ++i)
            if (clicked(algoButton(i))) runIndex = i;

        bool switchMap = IsKeyPressed(KEY_T) || clicked(DEMO_BUTTON);
        bool resetMap = IsKeyPressed(KEY_R) || clicked(RESET_BUTTON);
        bool clear = IsKeyPressed(KEY_C);
        bool wantsCompare = clicked(COMPARE_TAB) ||
                            (IsKeyPressed(KEY_TAB) && !compareMode);
        bool wantsLive = clicked(LIVE_TAB) ||
                         (IsKeyPressed(KEY_TAB) && compareMode);

        if (switchMap || resetMap)
        {
            if (switchMap) demoMode = !demoMode;
            grid = demoMode ? weightedMaze() : originalMaze();
            invalidate(selected, comparison, compareReady, selectedIndex, playback);
            paused = false;
        }
        else if (clear || editMaze(grid, IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
                                  IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)))
        {
            invalidate(selected, comparison, compareReady, selectedIndex, playback);
            paused = false;
        }

        if (wantsCompare)
        {
            compareMode = true;
            if (!compareReady)
            {
                for (int i = 0; i < 4; ++i)
                    comparison[i] = solve(grid, i);
                compareReady = true;
            }
            if (selectedIndex < 0) runIndex = 3; // Visualize A* by default.
        }
        if (wantsLive) compareMode = false;

        // Keep the comparison accurate when the user edits the maze in this mode.
        if (compareMode && !compareReady)
        {
            for (int i = 0; i < 4; ++i)
                comparison[i] = solve(grid, i);
            compareReady = true;
        }

        if (runIndex >= 0)
        {
            selectedIndex = runIndex;
            if (compareMode && compareReady)
                selected = comparison[runIndex];
            else
                selected = solve(grid, runIndex);
            playback = 0.0f;
            paused = false;
        }

        if (IsKeyPressed(KEY_SPACE) || clicked(PAUSE_BUTTON)) paused = !paused;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD) || clicked(PLUS_BUTTON))
            cellsPerSecond = min(120.0f, cellsPerSecond + 6.0f);
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT) || clicked(MINUS_BUTTON))
            cellsPerSecond = max(2.0f, cellsPerSecond - 6.0f);

        int totalVisits = static_cast<int>(selected.visitOrder.size());
        int totalPath = selected.found ? static_cast<int>(selected.path.size()) : 0;
        if (selectedIndex >= 0 && !paused)
            playback = min(static_cast<float>(totalVisits + totalPath),
                           playback + cellsPerSecond * GetFrameTime());
        int shownVisits = selectedIndex < 0 ? 0 :
            min(totalVisits, static_cast<int>(playback));
        int shownPath = selectedIndex < 0 ? 0 :
            max(0, min(totalPath, static_cast<int>(playback) - totalVisits));

        BeginDrawing();
        ClearBackground(C_BG);
        drawHeader();
        drawMazePanel(grid, selected, shownVisits, shownPath, demoMode,
                      paused, selectedIndex);
        drawSidebar(selectedIndex, selected, comparison, compareReady,
                    compareMode, shownVisits, shownPath, cellsPerSecond, paused);
        drawFooter();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}