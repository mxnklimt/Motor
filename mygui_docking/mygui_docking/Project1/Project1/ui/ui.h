//#pragma once
//#include <imgui.h>
//#include <string>
//#include <algorithm>
//
//struct SensorData {
//    float pressure1;    // 0-400 bar
//    float pressure2;    // 0-400 bar  
//    float pressure3;    // 0-60 bar
//    float flow1;        // 0.1-13 L/min
//    float flow2;        // 3.8-400 L/min
//    float temperature;  // -50-100 ℃
//    int rpm;           // 转速
//    char status[64];   // 马达状态
//    char faultInfo[64];// 故障信息
//};
//
//static SensorData sensorData = {
//    250.0f, 180.0f, 30.0f, 6.5f, 150.0f, 45.0f, 1200, u8"正常", u8"无故障"
//};
//
//static bool show_technical_window = true;
//static bool show_sensor_window = true;
//static bool show_status_window = true;
//
//// 辅助函数：根据数值获取颜色
//ImVec4 GetValueColor(float value, float min, float max) {
//    float normalized = (value - min) / (max - min);
//    if (normalized < 0.3f) {
//        return ImVec4(0.2f, 0.8f, 0.2f, 1.0f); // 绿色 - 安全
//    }
//    else if (normalized < 0.7f) {
//        return ImVec4(1.0f, 0.8f, 0.2f, 1.0f); // 黄色 - 警告
//    }
//    else {
//        return ImVec4(1.0f, 0.3f, 0.3f, 1.0f); // 红色 - 危险
//    }
//}
//
//// 温度专用颜色
//ImVec4 GetTemperatureColor(float temp) {
//    if (temp < 0) return ImVec4(0.4f, 0.6f, 1.0f, 1.0f);   // 蓝色 - 低温
//    if (temp < 50) return ImVec4(0.2f, 0.8f, 0.2f, 1.0f);  // 绿色 - 正常
//    if (temp < 80) return ImVec4(1.0f, 0.8f, 0.2f, 1.0f);  // 黄色 - 警告
//    return ImVec4(1.0f, 0.3f, 0.3f, 1.0f);                 // 红色 - 危险
//}
//
//// 绘制传感器卡片
//void DrawSensorCard(const char* label, float value, const char* unit, float min, float max,
//    const char* symbol = "P", ImVec4 cardColor = ImVec4(0.15f, 0.15f, 0.2f, 1.0f)) {
//    float progress = (value - min) / (max - min);
//    ImVec4 valueColor = GetValueColor(value, min, max);
//
//    // 卡片背景
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(label, ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.8f, 0.8f, 1.0f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示（大字体效果）
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "%s", unit);
//    ImGui::Spacing();
//
//    // 放大版进度条
//    ImVec4 progressColor = GetValueColor(value, min, max);
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.3f, 0.3f, 0.3f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, progressColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 范围显示
//    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 0.6f, 0.6f, 1.0f));
//    ImGui::Text(u8"范围: %.0f-%.0f", min, max);
//    ImGui::PopStyleColor();
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor();
//}
//
//// 绘制温度专用卡片
//void DrawTemperatureCard(float value) {
//    ImVec4 cardColor = ImVec4(0.2f, 0.15f, 0.15f, 1.0f);
//
//    const char* status = "NORMAL";
//    if (value < 0) status = "LOW";
//    if (value > 60) status = "HIGH";
//
//    float progress = (value + 50.0f) / (100.0f + 50.0f);
//    ImVec4 valueColor = GetTemperatureColor(value);
//
//    // 卡片背景
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"温度", ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.8f, 1.0f), "[T] %s", u8"温度");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), u8"°C");
//    ImGui::Spacing();
//
//    // 温度进度条
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.3f, 0.3f, 0.3f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态和范围
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text(u8"状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "范围: -50-100℃");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor();
//}
//
//// 绘制转速卡片
//void DrawRPMCard(int value) {
//    ImVec4 valueColor;
//    const char* status = "NORMAL";
//
//    if (value == 0) {
//        valueColor = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
//        status = "STOP";
//    }
//    else if (value < 1000) {
//        valueColor = ImVec4(0.2f, 0.8f, 0.2f, 1.0f);
//        status = "LOW";
//    }
//    else if (value < 2000) {
//        valueColor = ImVec4(1.0f, 0.8f, 0.2f, 1.0f);
//        status = "NORMAL";
//    }
//    else {
//        valueColor = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
//        status = "HIGH";
//    }
//
//    ImVec4 cardColor = ImVec4(0.15f, 0.15f, 0.2f, 1.0f);
//    // 计算转速进度（替代std::min）
//    float rpmProgress = value / 3000.0f;
//    if (rpmProgress > 1.0f) rpmProgress = 1.0f;
//    if (rpmProgress < 0.0f) rpmProgress = 0.0f;
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"转速", ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.8f, 1.0f, 0.8f, 1.0f), "[R] %s", u8"转速");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%d", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "RPM");
//    ImGui::Spacing();
//
//    // 转速指示条
//    //float rpmProgress = std::min(value / 3000.0f, 1.0f);
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.3f, 0.3f, 0.3f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(rpmProgress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态信息
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text("状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), u8"范围: 0-3000 RPM");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor();
//}
//
//// 状态卡片
//void DrawStatusCard(const char* label, const char* value, ImVec4 color, const char* symbol = "S") {
//    ImVec4 cardColor = ImVec4(0.15f, 0.15f, 0.2f, 1.0f);
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(label, ImVec2(200, 120), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.8f, 0.8f, 1.0f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, color);
//    ImGui::SetWindowFontScale(1.2f);
//    ImGui::TextWrapped("%s", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor();
//}
//
//// 在主循环中的ImGui::NewFrame()之后添加以下显示代码
//void ShowSensorDisplayWindows()
//{
//    // 传感器数据监控窗口 - 卡片式显示
//    if (show_sensor_window)
//    {
//        ImGui::Begin(u8"传感器数据监控", &show_sensor_window);
//
//        // 压力传感器卡片组
//        ImGui::TextColored(ImVec4(0.4f, 0.6f, 1.0f, 1.0f), u8"压力传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"压力1", sensorData.pressure1, u8"bar", 0, 400, "P1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力2", sensorData.pressure2, u8"bar", 0, 400, "P2");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力3", sensorData.pressure3, u8"bar", 0, 60, "P3");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 流量传感器卡片组
//        ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.6f, 1.0f), u8"流量传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"流量1", sensorData.flow1, u8"L/min", 0.1f, 13.0f, "F1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"流量2", sensorData.flow2, u8"L/min", 3.8f, 400.0f, "F2");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 温度和转速卡片组
//        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.4f, 1.0f), u8"其他传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawTemperatureCard(sensorData.temperature);
//        ImGui::SameLine();
//        DrawRPMCard(sensorData.rpm);
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//
//    // 状态监控窗口
//    if (show_status_window)
//    {
//        ImGui::Begin(u8"多排马达状态监控", &show_status_window);
//
//        // 状态卡片组
//        ImGui::TextColored(ImVec4(0.8f, 0.9f, 1.0f, 1.0f), u8"系统状态");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        ImVec4 statusColor = (strcmp(sensorData.status, u8"正常") == 0) ?
//            ImVec4(0.2f, 0.8f, 0.2f, 1.0f) : ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
//        DrawStatusCard(u8"健康状态", sensorData.status, statusColor, "H");
//
//        ImGui::SameLine();
//
//        ImVec4 faultColor = (strcmp(sensorData.faultInfo, u8"无故障") == 0) ?
//            ImVec4(0.2f, 0.8f, 0.2f, 1.0f) : ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
//        DrawStatusCard(u8"故障信息", sensorData.faultInfo, faultColor, "F");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 功能列表
//        ImGui::TextColored(ImVec4(0.8f, 0.9f, 1.0f, 1.0f), u8"系统功能");
//        ImGui::Separator();
//
//        ImGui::BeginChild("Functions", ImVec2(0, 120), true);
//        ImGui::Columns(2, "functions_columns", true);
//
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" 多传感器数据融合");
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" 故障诊断功能");
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" 健康管理功能");
//
//        ImGui::NextColumn();
//
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" CAN通讯输出(100Hz)");
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" 报警阈值设置");
//        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), u8" 断电记忆功能");
//
//        ImGui::Columns(1);
//        ImGui::EndChild();
//
//        ImGui::Spacing();
//
//        // 控制按钮
//        ImGui::BeginGroup();
//        if (ImGui::Button(u8"重置数据", ImVec2(120, 40)))
//        {
//            sensorData.pressure1 = 0;
//            sensorData.pressure2 = 0;
//            sensorData.pressure3 = 0;
//            sensorData.flow1 = 0.1f;
//            sensorData.flow2 = 3.8f;
//            sensorData.temperature = 20.0f;
//            sensorData.rpm = 0;
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"正常");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"无故障");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"模拟故障", ImVec2(120, 40)))
//        {
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"警告");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"压力异常");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"数据记录", ImVec2(120, 40)))
//        {
//            // 数据记录功能
//        }
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//}

//#pragma once
//#include <imgui.h>
//#include <string>
//#include <algorithm>
//
//struct SensorData {
//    float pressure1;    // 0-400 bar
//    float pressure2;    // 0-400 bar  
//    float pressure3;    // 0-60 bar
//    float flow1;        // 0.1-13 L/min
//    float flow2;        // 3.8-400 L/min
//    float temperature;  // -50-100 ℃
//    int rpm;           // 转速
//    char status[64];   // 马达状态
//    char faultInfo[64];// 故障信息
//};
//
//static SensorData sensorData = {
//    250.0f, 180.0f, 30.0f, 6.5f, 150.0f, 45.0f, 1200, u8"正常", u8"无故障"
//};
//
//static bool show_technical_window = true;
//static bool show_sensor_window = true;
//static bool show_status_window = true;
//
//// 应用优化的浅色主题 [1,3](@ref)
//void ApplyLightThemeColors()
//{
//    ImGuiStyle& style = ImGui::GetStyle();
//    ImVec4* colors = style.Colors;
//    
//    // 基础色调 - 柔和的浅色背景
//    colors[ImGuiCol_WindowBg] = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);
//    colors[ImGuiCol_ChildBg] = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);
//    colors[ImGuiCol_PopupBg] = ImVec4(0.98f, 0.98f, 0.99f, 0.98f);
//    
//    // 文字颜色 - 深色确保可读性
//    colors[ImGuiCol_Text] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
//    colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.62f, 1.00f);
//    
//    // 边框和分隔线
//    colors[ImGuiCol_Border] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);
//    colors[ImGuiCol_Separator] = ImVec4(0.80f, 0.80f, 0.82f, 1.00f);
//    
//    // 框架背景
//    colors[ImGuiCol_FrameBg] = ImVec4(0.92f, 0.92f, 0.93f, 1.00f);
//    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.88f, 0.88f, 0.89f, 1.00f);
//    colors[ImGuiCol_FrameBgActive] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);
//    
//    // 标题栏
//    colors[ImGuiCol_TitleBg] = ImVec4(0.92f, 0.92f, 0.94f, 1.00f);
//    colors[ImGuiCol_TitleBgActive] = ImVec4(0.88f, 0.88f, 0.90f, 1.00f);
//    
//    // 按钮颜色
//    colors[ImGuiCol_Button] = ImVec4(0.25f, 0.65f, 0.85f, 1.00f);
//    colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.60f, 0.80f, 1.00f);
//    colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.55f, 0.75f, 1.00f);
//    
//    // 其他样式调整 [4](@ref)
//    style.WindowRounding = 6.0f;
//    style.FrameRounding = 4.0f;
//    style.GrabRounding = 4.0f;
//    style.WindowBorderSize = 1.0f;
//    style.FrameBorderSize = 0.5f;
//}
//
//// 辅助函数：根据数值获取颜色（浅色主题优化）
//ImVec4 GetValueColor(float value, float min, float max) {
//    float normalized = (value - min) / (max - min);
//    if (normalized < 0.3f) {
//        return ImVec4(0.20f, 0.65f, 0.30f, 1.0f); // 深绿色 - 在浅色背景上更清晰
//    }
//    else if (normalized < 0.7f) {
//        return ImVec4(0.85f, 0.55f, 0.10f, 1.0f); // 琥珀色 - 替代黄色
//    }
//    else {
//        return ImVec4(0.80f, 0.25f, 0.25f, 1.0f); // 深红色
//    }
//}
//
//// 温度专用颜色（浅色主题优化）
//ImVec4 GetTemperatureColor(float temp) {
//    if (temp < 0) return ImVec4(0.25f, 0.45f, 0.85f, 1.0f);   // 深蓝色
//    if (temp < 50) return ImVec4(0.20f, 0.65f, 0.30f, 1.0f);  // 深绿色
//    if (temp < 80) return ImVec4(0.85f, 0.55f, 0.10f, 1.0f);  // 琥珀色
//    return ImVec4(0.80f, 0.25f, 0.25f, 1.0f);                 // 深红色
//}
//
//// 绘制传感器卡片（浅色主题优化）
//void DrawSensorCard(const char* label, float value, const char* unit, float min, float max,
//    const char* symbol = "P", ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f)) {
//    
//    float progress = (value - min) / (max - min);
//    ImVec4 valueColor = GetValueColor(value, min, max);
//
//    // 卡片样式 - 添加轻微阴影效果
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
//
//    ImGui::BeginChild(label, ImVec2(200, 140), true);
//
//    // 符号和标签 - 使用深色文字
//    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位 - 使用中等灰色
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "%s", unit);
//    ImGui::Spacing();
//
//    // 进度条样式优化
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 范围显示 - 浅灰色文字
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: %.0f-%.0f", min, max);
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(3);
//    ImGui::PopStyleColor(2);
//}
//
//// 绘制温度专用卡片（浅色主题优化）
//void DrawTemperatureCard(float value) {
//    ImVec4 cardColor = ImVec4(0.99f, 0.98f, 0.98f, 1.0f);
//
//    const char* status = "NORMAL";
//    if (value < 0) status = "LOW";
//    if (value > 60) status = "HIGH";
//
//    float progress = (value + 50.0f) / (100.0f + 50.0f);
//    ImVec4 valueColor = GetTemperatureColor(value);
//
//    // 卡片背景
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"温度", ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.25f, 0.15f, 0.15f, 1.0f), "[T] %s", u8"温度");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), u8"°C");
//    ImGui::Spacing();
//
//    // 温度进度条
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态和范围
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text(u8"状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), "范围: -50-100℃");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 绘制转速卡片（浅色主题优化）
//void DrawRPMCard(int value) {
//    ImVec4 valueColor;
//    const char* status = "NORMAL";
//
//    if (value == 0) {
//        valueColor = ImVec4(0.55f, 0.55f, 0.57f, 1.0f);
//        status = "STOP";
//    }
//    else if (value < 1000) {
//        valueColor = ImVec4(0.20f, 0.65f, 0.30f, 1.0f);
//        status = "LOW";
//    }
//    else if (value < 2000) {
//        valueColor = ImVec4(0.85f, 0.55f, 0.10f, 1.0f);
//        status = "NORMAL";
//    }
//    else {
//        valueColor = ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        status = "HIGH";
//    }
//
//    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);
//    float rpmProgress = value / 3000.0f;
//    if (rpmProgress > 1.0f) rpmProgress = 1.0f;
//    if (rpmProgress < 0.0f) rpmProgress = 0.0f;
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"转速", ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.15f, 0.20f, 0.15f, 1.0f), "[R] %s", u8"转速");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%d", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "RPM");
//    ImGui::Spacing();
//
//    // 转速指示条
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(rpmProgress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态信息
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text("状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: 0-3000 RPM");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 状态卡片（浅色主题优化）
//void DrawStatusCard(const char* label, const char* value, ImVec4 color, const char* symbol = "S") {
//    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(label, ImVec2(200, 120), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, color);
//    ImGui::SetWindowFontScale(1.2f);
//    ImGui::TextWrapped("%s", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 在主循环中的ImGui::NewFrame()之后添加以下显示代码
//void ShowSensorDisplayWindows()
//{
//    // 传感器数据监控窗口 - 卡片式显示
//    if (show_sensor_window)
//    {
//        ImGui::Begin(u8"传感器数据监控", &show_sensor_window);
//
//        // 压力传感器卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"压力传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"压力1", sensorData.pressure1, u8"bar", 0, 400, "P1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力2", sensorData.pressure2, u8"bar", 0, 400, "P2");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力3", sensorData.pressure3, u8"bar", 0, 60, "P3");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 流量传感器卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.65f, 0.45f, 1.0f), u8"流量传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"流量1", sensorData.flow1, u8"L/min", 0.1f, 13.0f, "F1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"流量2", sensorData.flow2, u8"L/min", 3.8f, 400.0f, "F2");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 温度和转速卡片组
//        ImGui::TextColored(ImVec4(0.75f, 0.55f, 0.25f, 1.0f), u8"其他传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawTemperatureCard(sensorData.temperature);
//        ImGui::SameLine();
//        DrawRPMCard(sensorData.rpm);
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//
//    // 状态监控窗口
//    if (show_status_window)
//    {
//        ImGui::Begin(u8"多排马达状态监控", &show_status_window);
//
//        // 状态卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统状态");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        ImVec4 statusColor = (strcmp(sensorData.status, u8"正常") == 0) ?
//            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        DrawStatusCard(u8"健康状态", sensorData.status, statusColor, "H");
//
//        ImGui::SameLine();
//
//        ImVec4 faultColor = (strcmp(sensorData.faultInfo, u8"无故障") == 0) ?
//            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        DrawStatusCard(u8"故障信息", sensorData.faultInfo, faultColor, "F");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 功能列表
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统功能");
//        ImGui::Separator();
//
//        ImGui::BeginChild("Functions", ImVec2(0, 120), true);
//        ImGui::Columns(2, "functions_columns", true);
//
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 多传感器数据融合");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 故障诊断功能");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 健康管理功能");
//
//        ImGui::NextColumn();
//
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" CAN通讯输出(100Hz)");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 报警阈值设置");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 断电记忆功能");
//
//        ImGui::Columns(1);
//        ImGui::EndChild();
//
//        ImGui::Spacing();
//
//        // 控制按钮
//        ImGui::BeginGroup();
//        if (ImGui::Button(u8"重置数据", ImVec2(120, 40)))
//        {
//            sensorData.pressure1 = 0;
//            sensorData.pressure2 = 0;
//            sensorData.pressure3 = 0;
//            sensorData.flow1 = 0.1f;
//            sensorData.flow2 = 3.8f;
//            sensorData.temperature = 20.0f;
//            sensorData.rpm = 0;
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"正常");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"无故障");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"模拟故障", ImVec2(120, 40)))
//        {
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"警告");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"压力异常");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"数据记录", ImVec2(120, 40)))
//        {
//            // 数据记录功能
//        }
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//}


//#pragma once
//#include <imgui.h>
//#include <string>
//#include <algorithm>
//
//struct SensorData {
//    float pressure1;    // 0-400 bar
//    float pressure2;    // 0-400 bar  
//    float pressure3;    // 0-60 bar
//    float flow1;        // 0.1-13 L/min
//    float flow2;        // 3.8-400 L/min
//    float temperature;  // -50-100 ℃
//    int rpm;           // 转速
//    bool isForward;    // 正转/反转状态
//    char status[64];   // 马达状态
//    char faultInfo[64];// 故障信息
//};
//
//static SensorData sensorData = {
//    250.0f, 180.0f, 30.0f, 6.5f, 150.0f, 45.0f, 1200, true, u8"正常", u8"无故障"
//};
//
//static bool show_technical_window = true;
//static bool show_sensor_window = true;
//static bool show_status_window = true;
//
//// 应用优化的浅色主题 [1,3](@ref)
//void ApplyLightThemeColors()
//{
//    ImGuiStyle& style = ImGui::GetStyle();
//    ImVec4* colors = style.Colors;
//    
//    // 基础色调 - 柔和的浅色背景
//    colors[ImGuiCol_WindowBg] = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);
//    colors[ImGuiCol_ChildBg] = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);
//    colors[ImGuiCol_PopupBg] = ImVec4(0.98f, 0.98f, 0.99f, 0.98f);
//    
//    // 文字颜色 - 深色确保可读性
//    colors[ImGuiCol_Text] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
//    colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.62f, 1.00f);
//    
//    // 边框和分隔线
//    colors[ImGuiCol_Border] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);
//    colors[ImGuiCol_Separator] = ImVec4(0.80f, 0.80f, 0.82f, 1.00f);
//    
//    // 框架背景
//    colors[ImGuiCol_FrameBg] = ImVec4(0.92f, 0.92f, 0.93f, 1.00f);
//    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.88f, 0.88f, 0.89f, 1.00f);
//    colors[ImGuiCol_FrameBgActive] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);
//    
//    // 标题栏
//    colors[ImGuiCol_TitleBg] = ImVec4(0.92f, 0.92f, 0.94f, 1.00f);
//    colors[ImGuiCol_TitleBgActive] = ImVec4(0.88f, 0.88f, 0.90f, 1.00f);
//    
//    // 按钮颜色
//    colors[ImGuiCol_Button] = ImVec4(0.25f, 0.65f, 0.85f, 1.00f);
//    colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.60f, 0.80f, 1.00f);
//    colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.55f, 0.75f, 1.00f);
//    
//    // 其他样式调整 [4](@ref)
//    style.WindowRounding = 6.0f;
//    style.FrameRounding = 4.0f;
//    style.GrabRounding = 4.0f;
//    style.WindowBorderSize = 1.0f;
//    style.FrameBorderSize = 0.5f;
//}
//
//// 辅助函数：根据数值获取颜色（浅色主题优化）
//ImVec4 GetValueColor(float value, float min, float max) {
//    float normalized = (value - min) / (max - min);
//    if (normalized < 0.3f) {
//        return ImVec4(0.20f, 0.65f, 0.30f, 1.0f); // 深绿色 - 在浅色背景上更清晰
//    }
//    else if (normalized < 0.7f) {
//        return ImVec4(0.85f, 0.55f, 0.10f, 1.0f); // 琥珀色 - 替代黄色
//    }
//    else {
//        return ImVec4(0.80f, 0.25f, 0.25f, 1.0f); // 深红色
//    }
//}
//
//// 温度专用颜色（浅色主题优化）
//ImVec4 GetTemperatureColor(float temp) {
//    if (temp < 0) return ImVec4(0.25f, 0.45f, 0.85f, 1.0f);   // 深蓝色
//    if (temp < 50) return ImVec4(0.20f, 0.65f, 0.30f, 1.0f);  // 深绿色
//    if (temp < 80) return ImVec4(0.85f, 0.55f, 0.10f, 1.0f);  // 琥珀色
//    return ImVec4(0.80f, 0.25f, 0.25f, 1.0f);                 // 深红色
//}
//
//// 绘制传感器卡片（浅色主题优化）
//void DrawSensorCard(const char* label, float value, const char* unit, float min, float max,
//    const char* symbol = "P", ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f)) {
//    
//    float progress = (value - min) / (max - min);
//    ImVec4 valueColor = GetValueColor(value, min, max);
//
//    // 卡片样式 - 添加轻微阴影效果
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
//
//    ImGui::BeginChild(label, ImVec2(200, 140), true);
//
//    // 符号和标签 - 使用深色文字
//    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位 - 使用中等灰色
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "%s", unit);
//    ImGui::Spacing();
//
//    // 进度条样式优化
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 范围显示 - 浅灰色文字
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: %.0f-%.0f", min, max);
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(3);
//    ImGui::PopStyleColor(2);
//}
//
//// 绘制温度专用卡片（浅色主题优化）
//void DrawTemperatureCard(float value) {
//    ImVec4 cardColor = ImVec4(0.99f, 0.98f, 0.98f, 1.0f);
//
//    const char* status = "NORMAL";
//    if (value < 0) status = "LOW";
//    if (value > 60) status = "HIGH";
//
//    float progress = (value + 50.0f) / (100.0f + 50.0f);
//    ImVec4 valueColor = GetTemperatureColor(value);
//
//    // 卡片背景
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"温度", ImVec2(200, 140), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.25f, 0.15f, 0.15f, 1.0f), "[T] %s", u8"温度");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%.1f", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), u8"°C");
//    ImGui::Spacing();
//
//    // 温度进度条
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态和范围
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text(u8"状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), "范围: -50-100℃");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 绘制转速卡片（浅色主题优化）- 新增正转/反转显示
//void DrawRPMCard(int value, bool isForward) {
//    ImVec4 valueColor;
//    const char* status = "NORMAL";
//    const char* direction = isForward ? u8"正转" : u8"反转";
//    ImVec4 directionColor = isForward ? ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//
//    if (value == 0) {
//        valueColor = ImVec4(0.55f, 0.55f, 0.57f, 1.0f);
//        status = "STOP";
//        direction = u8"停止";
//        directionColor = ImVec4(0.55f, 0.55f, 0.57f, 1.0f);
//    }
//    else if (value < 1000) {
//        valueColor = ImVec4(0.20f, 0.65f, 0.30f, 1.0f);
//        status = "LOW";
//    }
//    else if (value < 2000) {
//        valueColor = ImVec4(0.85f, 0.55f, 0.10f, 1.0f);
//        status = "NORMAL";
//    }
//    else {
//        valueColor = ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        status = "HIGH";
//    }
//
//    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);
//    float rpmProgress = value / 3000.0f;
//    if (rpmProgress > 1.0f) rpmProgress = 1.0f;
//    if (rpmProgress < 0.0f) rpmProgress = 0.0f;
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(u8"转速", ImVec2(200, 160), true); // 增加高度以容纳转向信息
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.15f, 0.20f, 0.15f, 1.0f), "[R] %s", u8"转速");
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::SetWindowFontScale(1.5f);
//    ImGui::Text("%d", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    // 单位
//    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "RPM");
//    ImGui::Spacing();
//
//    // 转向显示
//    ImGui::PushStyleColor(ImGuiCol_Text, directionColor);
//    ImGui::Text(u8"转向: %s", direction);
//    ImGui::PopStyleColor();
//    ImGui::Spacing();
//
//    // 转速指示条
//    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
//    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
//    ImGui::ProgressBar(rpmProgress, ImVec2(-1, 20), "");
//    ImGui::PopStyleColor(2);
//
//    // 状态信息
//    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
//    ImGui::Text("状态: %s", status);
//    ImGui::PopStyleColor();
//    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: 0-3000 RPM");
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 状态卡片（浅色主题优化）
//void DrawStatusCard(const char* label, const char* value, ImVec4 color, const char* symbol = "S") {
//    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);
//
//    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
//    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
//    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
//
//    ImGui::BeginChild(label, ImVec2(200, 120), true);
//
//    // 符号和标签
//    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
//    ImGui::Spacing();
//
//    // 数值显示
//    ImGui::PushStyleColor(ImGuiCol_Text, color);
//    ImGui::SetWindowFontScale(1.2f);
//    ImGui::TextWrapped("%s", value);
//    ImGui::SetWindowFontScale(1.0f);
//    ImGui::PopStyleColor();
//
//    ImGui::EndChild();
//    ImGui::PopStyleVar(2);
//    ImGui::PopStyleColor(2);
//}
//
//// 在主循环中的ImGui::NewFrame()之后添加以下显示代码
//void ShowSensorDisplayWindows()
//{
//    // 传感器数据监控窗口 - 卡片式显示
//    if (show_sensor_window)
//    {
//        ImGui::Begin(u8"传感器数据监控", &show_sensor_window);
//
//        // 压力传感器卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"压力传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"压力1", sensorData.pressure1, u8"bar", 0, 400, "P1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力2", sensorData.pressure2, u8"bar", 0, 400, "P2");
//        ImGui::SameLine();
//        DrawSensorCard(u8"压力3", sensorData.pressure3, u8"bar", 0, 60, "P3");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 流量传感器卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.65f, 0.45f, 1.0f), u8"流量传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawSensorCard(u8"流量1", sensorData.flow1, u8"L/min", 0.1f, 13.0f, "F1");
//        ImGui::SameLine();
//        DrawSensorCard(u8"流量2", sensorData.flow2, u8"L/min", 3.8f, 400.0f, "F2");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 温度和转速卡片组
//        ImGui::TextColored(ImVec4(0.75f, 0.55f, 0.25f, 1.0f), u8"其他传感器");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        DrawTemperatureCard(sensorData.temperature);
//        ImGui::SameLine();
//        DrawRPMCard(sensorData.rpm, sensorData.isForward); // 传入转向参数
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//
//    // 状态监控窗口
//    if (show_status_window)
//    {
//        ImGui::Begin(u8"多排马达状态监控", &show_status_window);
//
//        // 状态卡片组
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统状态");
//        ImGui::Separator();
//        ImGui::Spacing();
//
//        ImGui::BeginGroup();
//        ImVec4 statusColor = (strcmp(sensorData.status, u8"正常") == 0) ?
//            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        DrawStatusCard(u8"健康状态", sensorData.status, statusColor, "H");
//
//        ImGui::SameLine();
//
//        ImVec4 faultColor = (strcmp(sensorData.faultInfo, u8"无故障") == 0) ?
//            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
//        DrawStatusCard(u8"故障信息", sensorData.faultInfo, faultColor, "F");
//        ImGui::EndGroup();
//
//        ImGui::Spacing();
//        ImGui::Spacing();
//
//        // 功能列表
//        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统功能");
//        ImGui::Separator();
//
//        ImGui::BeginChild("Functions", ImVec2(0, 120), true);
//        ImGui::Columns(2, "functions_columns", true);
//
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 多传感器数据融合");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 故障诊断功能");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 健康管理功能");
//
//        ImGui::NextColumn();
//
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" CAN通讯输出(100Hz)");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 报警阈值设置");
//        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 断电记忆功能");
//
//        ImGui::Columns(1);
//        ImGui::EndChild();
//
//        ImGui::Spacing();
//
//        // 控制按钮 - 添加转向切换按钮
//        ImGui::BeginGroup();
//        if (ImGui::Button(u8"重置数据", ImVec2(120, 40)))
//        {
//            sensorData.pressure1 = 0;
//            sensorData.pressure2 = 0;
//            sensorData.pressure3 = 0;
//            sensorData.flow1 = 0.1f;
//            sensorData.flow2 = 3.8f;
//            sensorData.temperature = 20.0f;
//            sensorData.rpm = 0;
//            sensorData.isForward = true;
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"正常");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"无故障");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"模拟故障", ImVec2(120, 40)))
//        {
//            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"警告");
//            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"压力异常");
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"切换转向", ImVec2(120, 40)))
//        {
//            sensorData.isForward = !sensorData.isForward;
//            sensorData.rpm = sensorData.isForward ? abs(sensorData.rpm) : -abs(sensorData.rpm);
//        }
//
//        ImGui::SameLine();
//
//        if (ImGui::Button(u8"数据记录", ImVec2(120, 40)))
//        {
//            // 数据记录功能
//        }
//        ImGui::EndGroup();
//
//        ImGui::End();
//    }
//}

#pragma once
#include <imgui.h>
#include <string>
#include <algorithm>

struct SensorData {
    float pressure1;    // 0-400 bar
    float pressure2;    // 0-400 bar  
    float pressure3;    // 0-60 bar
    float flow1;        // 0.1-13 L/min
    float flow2;        // 3.8-400 L/min
    float temperature;  // -50-100 ℃
    int rpm;           // 转速
    bool isForward;    // 正转/反转状态
    char status[64];   // 马达状态
    char faultInfo[64];// 故障信息
};

// 报警阈值结构体
struct AlarmThresholds {
    float pressure1_min = 0.0f, pressure1_max = 400.0f;
    float pressure2_min = 0.0f, pressure2_max = 400.0f;
    float pressure3_min = 0.0f, pressure3_max = 60.0f;
    float flow1_min = 0.1f, flow1_max = 13.0f;
    float flow2_min = 3.8f, flow2_max = 400.0f;
    float temperature_min = -50.0f, temperature_max = 100.0f;
    int rpm_min = 0, rpm_max = 3000;
};

static SensorData sensorData = {
    250.0f, 180.0f, 30.0f, 6.5f, 150.0f, 45.0f, 1200, true, u8"正常", u8"无故障"
};

static AlarmThresholds alarmThresholds;
static bool show_technical_window = true;
static bool show_sensor_window = true;
static bool show_status_window = true;
static bool show_alarm_window = true; // 新增报警阈值窗口显示标志

// 应用优化的浅色主题 [1,3](@ref)
void ApplyLightThemeColors()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // 基础色调 - 柔和的浅色背景
    colors[ImGuiCol_WindowBg] = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.98f, 0.98f, 0.99f, 0.98f);

    // 文字颜色 - 深色确保可读性
    colors[ImGuiCol_Text] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.62f, 1.00f);

    // 边框和分隔线
    colors[ImGuiCol_Border] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.80f, 0.80f, 0.82f, 1.00f);

    // 框架背景
    colors[ImGuiCol_FrameBg] = ImVec4(0.92f, 0.92f, 0.93f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.88f, 0.88f, 0.89f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.85f, 0.85f, 0.86f, 1.00f);

    // 标题栏
    colors[ImGuiCol_TitleBg] = ImVec4(0.92f, 0.92f, 0.94f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.88f, 0.88f, 0.90f, 1.00f);

    // 按钮颜色
    colors[ImGuiCol_Button] = ImVec4(0.25f, 0.65f, 0.85f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.60f, 0.80f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.55f, 0.75f, 1.00f);

    // 其他样式调整 [4](@ref)
    style.WindowRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 0.5f;
}

// 辅助函数：根据数值获取颜色（浅色主题优化）
ImVec4 GetValueColor(float value, float min, float max) {
    float normalized = (value - min) / (max - min);
    if (normalized < 0.3f) {
        return ImVec4(0.20f, 0.65f, 0.30f, 1.0f); // 深绿色 - 在浅色背景上更清晰
    }
    else if (normalized < 0.7f) {
        return ImVec4(0.85f, 0.55f, 0.10f, 1.0f); // 琥珀色 - 替代黄色
    }
    else {
        return ImVec4(0.80f, 0.25f, 0.25f, 1.0f); // 深红色
    }
}

// 温度专用颜色（浅色主题优化）
ImVec4 GetTemperatureColor(float temp) {
    if (temp < 0) return ImVec4(0.25f, 0.45f, 0.85f, 1.0f);   // 深蓝色
    if (temp < 50) return ImVec4(0.20f, 0.65f, 0.30f, 1.0f);  // 深绿色
    if (temp < 80) return ImVec4(0.85f, 0.55f, 0.10f, 1.0f);  // 琥珀色
    return ImVec4(0.80f, 0.25f, 0.25f, 1.0f);                 // 深红色
}

// 绘制传感器卡片（浅色主题优化）
void DrawSensorCard(const char* label, float value, const char* unit, float min, float max,
    const char* symbol = "P", ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f)) {

    float progress = (value - min) / (max - min);
    ImVec4 valueColor = GetValueColor(value, min, max);

    // 卡片样式 - 添加轻微阴影效果
    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

    ImGui::BeginChild(label, ImVec2(200, 140), true);

    // 符号和标签 - 使用深色文字
    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
    ImGui::Spacing();

    // 数值显示
    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("%.1f", value);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();

    // 单位 - 使用中等灰色
    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "%s", unit);
    ImGui::Spacing();

    // 进度条样式优化
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
    ImGui::PopStyleColor(2);

    // 范围显示 - 浅灰色文字
    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: %.0f-%.0f", min, max);

    ImGui::EndChild();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor(2);
}

// 绘制温度专用卡片（浅色主题优化）
void DrawTemperatureCard(float value) {
    ImVec4 cardColor = ImVec4(0.99f, 0.98f, 0.98f, 1.0f);

    const char* status = "NORMAL";
    if (value < 0) status = "LOW";
    if (value > 60) status = "HIGH";

    float progress = (value + 50.0f) / (100.0f + 50.0f);
    ImVec4 valueColor = GetTemperatureColor(value);

    // 卡片背景
    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));

    ImGui::BeginChild(u8"温度", ImVec2(200, 140), true);

    // 符号和标签
    ImGui::TextColored(ImVec4(0.25f, 0.15f, 0.15f, 1.0f), "[T] %s", u8"温度");
    ImGui::Spacing();

    // 数值显示
    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("%.1f", value);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();

    // 单位
    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), u8"°C");
    ImGui::Spacing();

    // 温度进度条
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
    ImGui::ProgressBar(progress, ImVec2(-1, 30), "");
    ImGui::PopStyleColor(2);

    // 状态和范围
    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
    ImGui::Text(u8"状态: %s", status);
    ImGui::PopStyleColor();
    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), "范围: -50-100℃");

    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
}

// 绘制转速卡片（浅色主题优化）- 新增正转/反转显示
void DrawRPMCard(int value, bool isForward) {
    ImVec4 valueColor;
    const char* status = "NORMAL";
    const char* direction = isForward ? u8"正转" : u8"反转";
    ImVec4 directionColor = isForward ? ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);

    if (value == 0) {
        valueColor = ImVec4(0.55f, 0.55f, 0.57f, 1.0f);
        status = "STOP";
        direction = u8"停止";
        directionColor = ImVec4(0.55f, 0.55f, 0.57f, 1.0f);
    }
    else if (value < 1000) {
        valueColor = ImVec4(0.20f, 0.65f, 0.30f, 1.0f);
        status = "LOW";
    }
    else if (value < 2000) {
        valueColor = ImVec4(0.85f, 0.55f, 0.10f, 1.0f);
        status = "NORMAL";
    }
    else {
        valueColor = ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
        status = "HIGH";
    }

    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);
    float rpmProgress = value / 3000.0f;
    if (rpmProgress > 1.0f) rpmProgress = 1.0f;
    if (rpmProgress < 0.0f) rpmProgress = 0.0f;

    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));

    ImGui::BeginChild(u8"转速", ImVec2(200, 160), true); // 增加高度以容纳转向信息

    // 符号和标签
    ImGui::TextColored(ImVec4(0.15f, 0.20f, 0.15f, 1.0f), "[R] %s", u8"转速");
    ImGui::Spacing();

    // 数值显示
    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("%d", value);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();

    // 单位
    ImGui::TextColored(ImVec4(0.45f, 0.45f, 0.47f, 1.0f), "RPM");
    ImGui::Spacing();

    // 转向显示
    ImGui::PushStyleColor(ImGuiCol_Text, directionColor);
    ImGui::Text(u8"转向: %s", direction);
    ImGui::PopStyleColor();
    ImGui::Spacing();

    // 转速指示条
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.88f, 0.88f, 0.89f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, valueColor);
    ImGui::ProgressBar(rpmProgress, ImVec2(-1, 20), "");
    ImGui::PopStyleColor(2);

    // 状态信息
    ImGui::PushStyleColor(ImGuiCol_Text, valueColor);
    ImGui::Text("状态: %s", status);
    ImGui::PopStyleColor();
    ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.57f, 1.0f), u8"范围: 0-3000 RPM");

    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
}

// 状态卡片（浅色主题优化）
void DrawStatusCard(const char* label, const char* value, ImVec4 color, const char* symbol = "S") {
    ImVec4 cardColor = ImVec4(0.98f, 0.98f, 0.99f, 1.0f);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, cardColor);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.90f, 0.90f, 0.91f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));

    ImGui::BeginChild(label, ImVec2(200, 120), true);

    // 符号和标签
    ImGui::TextColored(ImVec4(0.15f, 0.15f, 0.25f, 1.0f), "[%s] %s", symbol, label);
    ImGui::Spacing();

    // 数值显示
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::SetWindowFontScale(1.2f);
    ImGui::TextWrapped("%s", value);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
}

// 报警阈值设置窗口
void ShowAlarmThresholdWindow()
{
    if (show_alarm_window)
    {
        ImGui::Begin(u8"报警阈值设置", &show_alarm_window, ImGuiWindowFlags_AlwaysAutoResize);

        ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), u8"压力传感器阈值设置");
        ImGui::Separator();

        // 压力传感器阈值设置
        ImGui::InputFloat(u8"压力1最小值(bar)", &alarmThresholds.pressure1_min);
        ImGui::InputFloat(u8"压力1最大值(bar)", &alarmThresholds.pressure1_max);

        ImGui::InputFloat(u8"压力2最小值(bar)", &alarmThresholds.pressure2_min);
        ImGui::InputFloat(u8"压力2最大值(bar)", &alarmThresholds.pressure2_max);

        ImGui::InputFloat(u8"压力3最小值(bar)", &alarmThresholds.pressure3_min);
        ImGui::InputFloat(u8"压力3最大值(bar)", &alarmThresholds.pressure3_max);

        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.2f, 0.6f, 0.2f, 1.0f), u8"流量传感器阈值设置");
        ImGui::Separator();

        // 流量传感器阈值设置
        ImGui::InputFloat(u8"流量1最小值(L/min)", &alarmThresholds.flow1_min);
        ImGui::InputFloat(u8"流量1最大值(L/min)", &alarmThresholds.flow1_max);

        ImGui::InputFloat(u8"流量2最小值(L/min)", &alarmThresholds.flow2_min);
        ImGui::InputFloat(u8"流量2最大值(L/min)", &alarmThresholds.flow2_max);

        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.2f, 0.4f, 0.8f, 1.0f), u8"其他传感器阈值设置");
        ImGui::Separator();

        // 温度和转速阈值设置
        ImGui::InputFloat(u8"温度最小值", &alarmThresholds.temperature_min);
        ImGui::InputFloat(u8"温度最大值", &alarmThresholds.temperature_max);

        ImGui::InputInt(u8"转速最小值(RPM)", &alarmThresholds.rpm_min);
        ImGui::InputInt(u8"转速最大值(RPM)", &alarmThresholds.rpm_max);

        ImGui::Spacing();
        ImGui::Separator();

        // 下发按钮
        if (ImGui::Button(u8"下发阈值设置", ImVec2(200, 40)))
        {
            // 这里可以添加下发阈值的逻辑
            // 例如：保存到设备、发送到控制器等
        }

        ImGui::SameLine();

        // 重置按钮
        if (ImGui::Button(u8"重置为默认值", ImVec2(200, 40)))
        {
            alarmThresholds = AlarmThresholds(); // 重置为默认值
        }

        ImGui::End();
    }
}

// 在主循环中的ImGui::NewFrame()之后添加以下显示代码
void ShowSensorDisplayWindows()
{
    // 传感器数据监控窗口 - 卡片式显示
    if (show_sensor_window)
    {
        ImGui::Begin(u8"传感器数据监控", &show_sensor_window);

        // 压力传感器卡片组
        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"压力传感器");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginGroup();
        DrawSensorCard(u8"压力1", sensorData.pressure1, u8"bar", 0, 400, "P1");
        ImGui::SameLine();
        DrawSensorCard(u8"压力2", sensorData.pressure2, u8"bar", 0, 400, "P2");
        ImGui::SameLine();
        DrawSensorCard(u8"压力3", sensorData.pressure3, u8"bar", 0, 60, "P3");
        ImGui::EndGroup();

        ImGui::Spacing();
        ImGui::Spacing();

        // 流量传感器卡片组
        ImGui::TextColored(ImVec4(0.25f, 0.65f, 0.45f, 1.0f), u8"流量传感器");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginGroup();
        DrawSensorCard(u8"流量1", sensorData.flow1, u8"L/min", 0.1f, 13.0f, "F1");
        ImGui::SameLine();
        DrawSensorCard(u8"流量2", sensorData.flow2, u8"L/min", 3.8f, 400.0f, "F2");
        ImGui::EndGroup();

        ImGui::Spacing();
        ImGui::Spacing();

        // 温度和转速卡片组
        ImGui::TextColored(ImVec4(0.75f, 0.55f, 0.25f, 1.0f), u8"其他传感器");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginGroup();
        DrawTemperatureCard(sensorData.temperature);
        ImGui::SameLine();
        DrawRPMCard(sensorData.rpm, sensorData.isForward); // 传入转向参数
        ImGui::EndGroup();

        ImGui::End();
    }

    // 状态监控窗口
    if (show_status_window)
    {
        ImGui::Begin(u8"多排马达状态监控", &show_status_window);

        // 状态卡片组
        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统状态");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginGroup();
        ImVec4 statusColor = (strcmp(sensorData.status, u8"正常") == 0) ?
            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
        DrawStatusCard(u8"健康状态", sensorData.status, statusColor, "H");

        ImGui::SameLine();

        ImVec4 faultColor = (strcmp(sensorData.faultInfo, u8"无故障") == 0) ?
            ImVec4(0.20f, 0.65f, 0.30f, 1.0f) : ImVec4(0.80f, 0.25f, 0.25f, 1.0f);
        DrawStatusCard(u8"故障信息", sensorData.faultInfo, faultColor, "F");
        ImGui::EndGroup();

        ImGui::Spacing();
        ImGui::Spacing();

        // 功能列表
        ImGui::TextColored(ImVec4(0.25f, 0.45f, 0.75f, 1.0f), u8"系统功能");
        ImGui::Separator();

        ImGui::BeginChild("Functions", ImVec2(0, 120), true);
        ImGui::Columns(2, "functions_columns", true);

        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 多传感器数据融合");
        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 故障诊断功能");
        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 健康管理功能");

        ImGui::NextColumn();

        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" CAN通讯输出(100Hz)");
        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 报警阈值设置");
        ImGui::TextColored(ImVec4(0.20f, 0.65f, 0.30f, 1.0f), u8" 断电记忆功能");

        ImGui::Columns(1);
        ImGui::EndChild();

        ImGui::Spacing();

        // 控制按钮 - 添加转向切换按钮
        ImGui::BeginGroup();
        if (ImGui::Button(u8"重置数据", ImVec2(120, 40)))
        {
            sensorData.pressure1 = 0;
            sensorData.pressure2 = 0;
            sensorData.pressure3 = 0;
            sensorData.flow1 = 0.1f;
            sensorData.flow2 = 3.8f;
            sensorData.temperature = 20.0f;
            sensorData.rpm = 0;
            sensorData.isForward = true;
            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"正常");
            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"无故障");
        }

        ImGui::SameLine();

        if (ImGui::Button(u8"模拟故障", ImVec2(120, 40)))
        {
            strcpy_s(sensorData.status, sizeof(sensorData.status), u8"警告");
            strcpy_s(sensorData.faultInfo, sizeof(sensorData.faultInfo), u8"压力异常");
        }

        ImGui::SameLine();

        if (ImGui::Button(u8"切换转向", ImVec2(120, 40)))
        {
            sensorData.isForward = !sensorData.isForward;
            sensorData.rpm = sensorData.isForward ? abs(sensorData.rpm) : -abs(sensorData.rpm);
        }

        ImGui::SameLine();

        if (ImGui::Button(u8"数据记录", ImVec2(120, 40)))
        {
            // 数据记录功能
        }
        ImGui::EndGroup();

        ImGui::End();
    }

    // 显示报警阈值设置窗口
    ShowAlarmThresholdWindow();
}