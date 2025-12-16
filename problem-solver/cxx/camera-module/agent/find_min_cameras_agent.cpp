#include "find_min_cameras_agent.hpp"
#include "keynodes/camera_keynodes.hpp"
#include <sc-memory/sc_memory.hpp>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

FindMinCamerasAgent::FindMinCamerasAgent()
{
  m_logger =
      utils::ScLogger(utils::ScLogger::ScLogType::File, "logs/FindMinCamerasAgent.log", utils::ScLogLevel::Debug);
}


ScAddr FindMinCamerasAgent::GetActionClass() const
{
    return CameraKeynodes::action_find_min_cameras;
}

// Хэш-функция для ScAddr
struct ScAddrHash {
    size_t operator()(const ScAddr& addr) const {
        return addr.Hash();
    }
};

// Компаратор для ScAddr
struct ScAddrEqual {
    bool operator()(const ScAddr& a, const ScAddr& b) const {
        return a.Hash() == b.Hash();
    }
};

// Простой жадный алгоритм покрытия
vector<ScAddr> findMinCameraCover(
    const unordered_map<ScAddr, vector<ScAddr>, ScAddrHash, ScAddrEqual>& cameraCoverage,
    const vector<ScAddr>& allZones)
{
    vector<ScAddr> selectedCameras;
    vector<bool> covered(allZones.size(), false);
    
    // Простой жадный алгоритм
    while (true) {
        // Находим камеру, покрывающую максимум непокрытых зон
        ScAddr bestCamera;
        size_t bestCoverage = 0;
        size_t bestCameraIndex = 0;
        
        size_t cameraIdx = 0;
        for (const auto& [camera, zones] : cameraCoverage) {
            size_t uncoveredCount = 0;
            for (const auto& zone : zones) {
                // Находим индекс зоны
                for (size_t i = 0; i < allZones.size(); i++) {
                    if (allZones[i].Hash() == zone.Hash() && !covered[i]) {
                        uncoveredCount++;
                        break;
                    }
                }
            }
            
            if (uncoveredCount > bestCoverage) {
                bestCoverage = uncoveredCount;
                bestCamera = camera;
                bestCameraIndex = cameraIdx;
            }
            cameraIdx++;
        }
        
        if (bestCoverage == 0) break; // Все зоны покрыты
        
        // Добавляем камеру
        selectedCameras.push_back(bestCamera);
        
        // Помечаем покрытые зоны
        const auto& zones = cameraCoverage.at(bestCamera);
        for (const auto& zone : zones) {
            for (size_t i = 0; i < allZones.size(); i++) {
                if (allZones[i].Hash() == zone.Hash()) {
                    covered[i] = true;
                }
            }
        }
    }
    
    return selectedCameras;
}

ScResult FindMinCamerasAgent::DoProgram(ScAction & action)
{
    m_logger.Info("FindMinCamerasAgent started");
    
    // Собираем все камеры
    vector<ScAddr> cameras;
    ScIterator3Ptr itCam = m_context.CreateIterator3(
        CameraKeynodes::concept_camera,
        ScType::ConstPermPosArc,
        ScType::ConstNode
    );
    while (itCam->Next()) {
        cameras.push_back(itCam->Get(2));
        m_logger.Debug("Found camera: " + std::to_string(itCam->Get(2).Hash()));
    }
    
    // Собираем все зоны
    vector<ScAddr> allZones;
    ScIterator3Ptr itZone = m_context.CreateIterator3(
        CameraKeynodes::concept_zone,
        ScType::ConstPermPosArc,
        ScType::ConstNode
    );
    while (itZone->Next()) {
        allZones.push_back(itZone->Get(2));
        m_logger.Debug("Found zone: " + std::to_string(itZone->Get(2).Hash()));
    }
    
    // Строим отображение камера -> зоны
    unordered_map<ScAddr, vector<ScAddr>, ScAddrHash, ScAddrEqual> cameraCoverage;
    
    for (const auto& camera : cameras) {
        vector<ScAddr> zones;
        ScIterator5Ptr itCover = m_context.CreateIterator5(
            camera,
            ScType::ConstCommonArc,
            ScType::Unknown,
            ScType::ConstPermPosArc,
            CameraKeynodes::nrel_covers
        );
        while (itCover->Next()) {
            ScAddr zone = itCover->Get(2);
            zones.push_back(zone);
            m_logger.Debug("Camera " + std::to_string(camera.Hash()) + 
                          " covers zone " + std::to_string(zone.Hash()));
        }
        cameraCoverage[camera] = zones;
    }
    
    // Находим минимальное покрытие
    vector<ScAddr> selectedCameras = findMinCameraCover(cameraCoverage, allZones);
    
    // Создаем результат
    ScStructure result = m_context.GenerateStructure();
    for (const auto& cam : selectedCameras) {
        result << cam;
        m_logger.Info("Selected camera: " + std::to_string(cam.Hash()));
    }
    
    action.SetResult(result);
    m_logger.Info("FindMinCamerasAgent finished, selected " + 
                  std::to_string(selectedCameras.size()) + " cameras");
    
    return action.FinishSuccessfully();
}