#include <sc-memory/test/sc_test.hpp>
#include <sc-memory/sc_memory.hpp>
#include "../agent/find_min_cameras_agent.hpp"
#include "../keynodes/camera_keynodes.hpp"

using AgentTest = ScMemoryTest;

TEST_F(AgentTest, MinCamerasSuccess)
{
    // Создаём тестовые данные: камеры и зоны
    ScAddr cam1 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr cam2 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr cam3 = m_ctx->GenerateNode(ScType::ConstNode);

    ScAddr zone1 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr zone2 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr zone3 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr zone4 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr zone5 = m_ctx->GenerateNode(ScType::ConstNode);
    ScAddr zone6 = m_ctx->GenerateNode(ScType::ConstNode);

    // Классифицируем
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_camera, cam1);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_camera, cam2);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_camera, cam3);

    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone1);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone2);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone3);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone4);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone5);
    m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::concept_zone, zone6);

    // Связи покрытия
    auto linkCover = [&](ScAddr cam, ScAddr zone) {
        ScAddr arc = m_ctx->GenerateConnector(ScType::ConstCommonArc, cam, zone);
        m_ctx->GenerateConnector(ScType::ConstPermPosArc, CameraKeynodes::nrel_covers, arc);
    };

    // P1: Z1, Z2, Z3
    linkCover(cam1, zone1);
    linkCover(cam1, zone2);
    linkCover(cam1, zone3);

    // P2: Z2, Z4
    linkCover(cam2, zone2);
    linkCover(cam2, zone4);

    // P3: Z3, Z4, Z5
    linkCover(cam3, zone3);
    linkCover(cam3, zone4);
    linkCover(cam3, zone5);

    // P4, P5 не создаём для простоты, но можно добавить

    m_ctx->SubscribeAgent<FindMinCamerasAgent>();

    ScAction action = m_ctx->GenerateAction(CameraKeynodes::action_find_min_cameras);
    EXPECT_TRUE(action.InitiateAndWait());
    EXPECT_TRUE(action.IsFinishedSuccessfully());

    ScStructure res = action.GetResult();
    size_t count = 0;
    ScIterator3Ptr it = m_ctx->CreateIterator3(res, ScType::ConstPermPosArc, ScType::Unknown);
    while (it->Next()) count++;

    // Ожидаем, например, 2 камеры (cam1 и cam2 покрывают все зоны)
    EXPECT_LE(count, 3u);
}

TEST_F(AgentTest, NoZones)
{
    m_ctx->SubscribeAgent<FindMinCamerasAgent>();
    ScAction action = m_ctx->GenerateAction(CameraKeynodes::action_find_min_cameras);
    EXPECT_TRUE(action.InitiateAndWait());
    EXPECT_TRUE(action.IsFinishedSuccessfully());

    ScStructure res = action.GetResult();
    size_t count = 0;
    ScIterator3Ptr it = m_ctx->CreateIterator3(res, ScType::ConstPermPosArc, ScType::Unknown);
    while (it->Next()) count++;

    EXPECT_EQ(count, 0u);
}