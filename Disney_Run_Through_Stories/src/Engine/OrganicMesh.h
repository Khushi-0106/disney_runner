#ifndef ORGANIC_MESH_H
#define ORGANIC_MESH_H

#include "Mesh.h"
#include <glm/glm.hpp>
#include <vector>

namespace OrganicMesh {

    // Geometric primitives
    void addSphere(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                   const glm::vec3& center, float radius, int rings, int sectors, const glm::vec4& color);

    void addEllipsoid(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                      const glm::vec3& center, const glm::vec3& radii, int rings, int sectors, const glm::vec4& color);

    void addTaperedCylinder(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                            const glm::vec3& base, const glm::vec3& top, float rBase, float rTop, int sectors, const glm::vec4& color);

    void addDisneyFace(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                       const glm::vec3& headCenter, float headRadius, const glm::vec4& skinColor,
                       const glm::vec4& eyeColor, const glm::vec4& lipColor);

    void addHairBun(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                    const glm::vec3& headCenter, float headRadius, const glm::vec4& hairColor);

    void addLongHairBraids(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                           const glm::vec3& headCenter, float headRadius, const glm::vec4& hairColor);

    void addFlowingDress(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                         const glm::vec3& waistPos, float waistR, float bottomR, float height,
                         int rings, int sectors, const glm::vec4& dressColor);

    void addCape(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                 const glm::vec3& shoulderPos, float width, float length, const glm::vec4& capeColor);

    void addCrownOrHat(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                       const glm::vec3& headTop, int style, const glm::vec4& color);

    // Humanoid limb generator with joint angles for skeletal posing
    void addArticulatedLimb(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                            const glm::vec3& rootJoint, const glm::vec3& midJoint, const glm::vec3& endJoint,
                            float upperR, float lowerR, const glm::vec4& skinColor, const glm::vec4& clothingColor);

    // Hero Character Builders
    Mesh* createCinderellaMesh();
    Mesh* createSnowWhiteMesh();
    Mesh* createAladdinMesh();
    Mesh* createRapunzelMesh();
    Mesh* createSimbaMesh();
    Mesh* createArielMesh();
    Mesh* createPeterPanMesh();
    Mesh* createElsaMesh();

    // Villain Antagonist Builders
    Mesh* createLadyTremaineMesh();
    Mesh* createEvilQueenMesh();
    Mesh* createJafarMesh();
    Mesh* createMotherGothelMesh();
    Mesh* createScarMesh();
    Mesh* createUrsulaMesh();
    Mesh* createCaptainHookMesh();
    Mesh* createPrinceHansMesh();

    // Environment & Gameplay Builders
    Mesh* createRoadSegmentMesh(float length, float width, const glm::vec4& roadColor, const glm::vec4& borderColor);
    Mesh* createHurdleObstacleMesh(const glm::vec4& color);
    Mesh* createOverheadObstacleMesh(const glm::vec4& color);
    Mesh* createBlockerObstacleMesh(const glm::vec4& color);
    Mesh* createCollectibleMesh(int worldIndex);
    Mesh* createPowerUpMesh(int powerUpType);
    Mesh* createCastleTowerMesh(const glm::vec4& stoneColor, const glm::vec4& roofColor);
    Mesh* createEnchantedTreeMesh();
    Mesh* createIceSpireMesh();
}

#endif // ORGANIC_MESH_H
