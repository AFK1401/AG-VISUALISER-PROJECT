#include <imgui.h>
#include <imgui-SFML.h>
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <optional>
#include <vector>
#include <random>
#include <stack> 
#include <string>

enum SortType { BUBBLE_SORT, SELECTION_SORT, INSERTION_SORT, QUICK_SORT };

// Global State
int currentArraySize = 50;
std::vector<int> arrayData;
SortType currentAlgorithm = BUBBLE_SORT;
bool isSorting = true;

int sort_i = 0, sort_j = 0, min_index = 0;
std::stack<std::pair<int, int>> qsStack;
int qs_low = 0, qs_high = 0, qs_pivot = 0, qs_i = 0, qs_j = 0;
bool isPartitioning = false;

void randomizeArray(std::vector<int>& arr, int size) {
    arr.clear();
    for (int i = 0; i < size; i++) arr.push_back(rand() % 500 + 50);
}

void initSort() {
    isSorting = true; sort_i = 0; sort_j = 0; min_index = 0;
    if (currentAlgorithm == SELECTION_SORT) sort_j = 1;
    else if (currentAlgorithm == INSERTION_SORT) { sort_i = 1; sort_j = 1; }
    else if (currentAlgorithm == QUICK_SORT) {
        while (!qsStack.empty()) qsStack.pop();
        qsStack.push({0, (int)arrayData.size() - 1});
        isPartitioning = false;
    }
}

int main() {
    randomizeArray(arrayData, currentArraySize);
    initSort();

   sf::RenderWindow window(sf::VideoMode({800, 600}), "Algorithm Visualizer Engine");
    window.setFramerateLimit(60);

    // --- THE REAL FIX: Setup fonts BEFORE turning ImGui on ---
    ImGui::CreateContext(); // 1. Create the blank memory space first
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear(); 
    io.Fonts->AddFontFromFileTTF("NotoSansMono-Regular.ttf", 24.0f);

    // 3. Turn on ImGui (It will auto-detect Arial and build the texture for us!)
    if (!ImGui::SFML::Init(window)) return -1;

    // Scale up the slider and button boxes to fit the new big font
    ImGui::GetStyle().ScaleAllSizes(2.0f);     
    ImGui::GetStyle().Colors[ImGuiCol_WindowBg] = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);
    // ---------------------------------------------------------
    // ------------------------------------------------
    // ---------------------------------------------------------------

    
    sf::Clock deltaClock; // Tracks time between frames for smooth UI

    while (window.isOpen()) {
        
        while (const std::optional event = window.pollEvent()) {
            // 2. Pass events to ImGui first
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) window.close();
        } 

        // 3. Update ImGui internal state
        ImGui::SFML::Update(window, deltaClock.restart());

        // --- 4. BUILD THE UI WINDOW ---
        ImGui::Begin("Control Panel");
        
        const char* algorithms[] = { "Bubble Sort", "Selection Sort", "Insertion Sort", "Quick Sort" };
        static int currentItem = 0;
        
        // Dropdown Menu
        if (ImGui::Combo("Algorithm", &currentItem, algorithms, IM_ARRAYSIZE(algorithms))) {
            currentAlgorithm = static_cast<SortType>(currentItem);
            randomizeArray(arrayData, currentArraySize);
            initSort();
        }

        // --- CLEAN SLIDER ---
        if (ImGui::SliderInt("Array Size", &currentArraySize, 10, 400)) {
            randomizeArray(arrayData, currentArraySize);
            initSort();
        }
        // --------------------------------------------------------------

        // Clickable Buttons
        if (ImGui::Button(isSorting ? "Pause" : "Play")) isSorting = !isSorting;
        ImGui::SameLine();
        if (ImGui::Button("Shuffle")) { randomizeArray(arrayData, currentArraySize); initSort(); }

        ImGui::End();
        // ------------------------------

        int highlight1 = -1, highlight2 = -1, highlightPivot = -1;

        // --- SORTING MATH ---
        if (isSorting) {
            if (currentAlgorithm == BUBBLE_SORT) {
                if (sort_i < arrayData.size() - 1) {
                    if (sort_j < arrayData.size() - sort_i - 1) {
                        if (arrayData[sort_j] > arrayData[sort_j + 1]) std::swap(arrayData[sort_j], arrayData[sort_j + 1]);
                        highlight1 = sort_j; highlight2 = sort_j + 1; sort_j++; 
                    } else { sort_i++; sort_j = 0; }
                } else isSorting = false; 
            } 
            else if (currentAlgorithm == SELECTION_SORT) {
                if (sort_i < arrayData.size() - 1) {
                    if (sort_j < arrayData.size()) {
                        if (arrayData[sort_j] < arrayData[min_index]) min_index = sort_j;
                        highlight1 = sort_j; highlight2 = min_index; sort_j++;
                    } else {
                        std::swap(arrayData[sort_i], arrayData[min_index]);
                        sort_i++; min_index = sort_i; sort_j = sort_i + 1;
                    }
                } else isSorting = false;
            }
            else if (currentAlgorithm == INSERTION_SORT) {
                if (sort_i < arrayData.size()) {
                    if (sort_j > 0 && arrayData[sort_j - 1] > arrayData[sort_j]) {
                        std::swap(arrayData[sort_j], arrayData[sort_j - 1]);
                        highlight1 = sort_j; highlight2 = sort_j - 1; sort_j--;
                    } else { sort_i++; sort_j = sort_i; }
                } else isSorting = false;
            }
            else if (currentAlgorithm == QUICK_SORT) {
                if (!isPartitioning) {
                    if (qsStack.empty()) isSorting = false;
                    else {
                        qs_low = qsStack.top().first; qs_high = qsStack.top().second;
                        qsStack.pop(); qs_pivot = arrayData[qs_high];
                        qs_i = qs_low - 1; qs_j = qs_low; isPartitioning = true;
                    }
                } else {
                    if (qs_j <= qs_high - 1) {
                        if (arrayData[qs_j] < qs_pivot) { qs_i++; std::swap(arrayData[qs_i], arrayData[qs_j]); }
                        highlight1 = qs_j; highlight2 = qs_i; highlightPivot = qs_high; qs_j++;
                    } else {
                        std::swap(arrayData[qs_i + 1], arrayData[qs_high]);
                        int pi = qs_i + 1;
                        if (pi - 1 > qs_low) qsStack.push({qs_low, pi - 1});
                        if (pi + 1 < qs_high) qsStack.push({pi + 1, qs_high});
                        isPartitioning = false;
                    }
                }
            }
        }

        // --- RENDERING ---
        window.clear(sf::Color::Black); 
        float barWidth = 800.f / arrayData.size(); 

        for (size_t k = 0; k < arrayData.size(); k++) {
            sf::RectangleShape bar({barWidth - 2.f, (float)arrayData[k]}); 
            bar.setPosition({k * barWidth, 600.f - (float)arrayData[k]});
            
            if (!isSorting) bar.setFillColor(sf::Color::Green);
            else if (k == highlightPivot) bar.setFillColor(sf::Color::Blue);
            else if (k == highlight1 || k == highlight2) bar.setFillColor(sf::Color::Red);
            else bar.setFillColor(sf::Color::White);

            window.draw(bar);
        }

        // 5. Draw the UI on top of everything else
        ImGui::SFML::Render(window);

        window.display();               
    }

    // 6. Clean up memory before exiting
    ImGui::SFML::Shutdown();
    return 0;
}