#ifndef Bone_hpp
#define Bone_hpp

#include "Base/Math/Math.hpp"
#include <cassert>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

struct KeyPosition
{
    Vec3 position;
    float timeStamp;
};

struct KeyRotation
{
    Quat orientation;
    float timeStamp;
};

struct KeyScale
{
    Vec3 scale;
    float timeStamp;
};

class Bone
{
private:
    std::vector<KeyPosition> m_Positions;
    std::vector<KeyRotation> m_Rotations;
    std::vector<KeyScale> m_Scales;
    int m_NumPositions;
    int m_NumRotations;
    int m_NumScalings;

    Mat4 m_LocalTransform;
    std::string m_Name;
    int m_ID;

public:

    /*reads keyframes from aiNodeAnim*/
    Bone(const std::string& name, int ID, const aiNodeAnim* channel)
        :
        m_Name(name),
        m_ID(ID),
        m_LocalTransform(1.0f)
    {
        m_NumPositions = channel->mNumPositionKeys;
        for (int positionIndex = 0; positionIndex < m_NumPositions; ++positionIndex)
        {
            aiVector3D aiPosition = channel->mPositionKeys[positionIndex].mValue;
            float timeStamp = channel->mPositionKeys[positionIndex].mTime;
            KeyPosition data;
            data.position.x = aiPosition.x;
            data.position.y = aiPosition.y;
            data.position.z = aiPosition.z;
            data.timeStamp = timeStamp;
            m_Positions.push_back(data);
        }

        m_NumRotations = channel->mNumRotationKeys;
        for (int rotationIndex = 0; rotationIndex < m_NumRotations; ++rotationIndex)
        {
            aiQuaternion aiOrientation = channel->mRotationKeys[rotationIndex].mValue;
            float timeStamp = channel->mRotationKeys[rotationIndex].mTime;
            KeyRotation data;
            data.orientation.w = aiOrientation.w;
            data.orientation.x = aiOrientation.x;
            data.orientation.y = aiOrientation.y;
            data.orientation.z = aiOrientation.z;
            data.timeStamp = timeStamp;
            m_Rotations.push_back(data);
        }

        m_NumScalings = channel->mNumScalingKeys;
        for (int keyIndex = 0; keyIndex < m_NumScalings; ++keyIndex)
        {
            aiVector3D scale = channel->mScalingKeys[keyIndex].mValue;
            float timeStamp = channel->mScalingKeys[keyIndex].mTime;
            KeyScale data;
            data.scale.x = scale.x;
            data.scale.y = scale.y;
            data.scale.z = scale.z;
            data.timeStamp = timeStamp;
            m_Scales.push_back(data);
        }
    }

    /*interpolates  b/w positions,rotations & scaling keys based on the curren time of
    the animation and prepares the local transformation matrix by combining all keys
    tranformations*/
    void onUpdate(float animationTime)
    {
        Mat4 translation = InterpolatePosition(animationTime);
        Mat4 rotation = InterpolateRotation(animationTime);
        Mat4 scale = InterpolateScaling(animationTime);
        m_LocalTransform = translation * rotation * scale;
    }

    Mat4 GetLocalTransform() { return m_LocalTransform; }
    std::string GetBoneName() const { return m_Name; }
    int GetBoneID() { return m_ID; }


    /* Gets the current index on mKeyPositions to interpolate to based on
    the current animation time*/
    int GetPositionIndex(float animationTime)
    {
        // TODO std::lower_bound
        for (int index = 0; index < m_NumPositions - 1; ++index)
        {
            if (animationTime < m_Positions[index + 1].timeStamp)
                return index;
        }
        assert(0);
    }

    /* Gets the current index on mKeyRotations to interpolate to based on the
    current animation time*/
    int GetRotationIndex(float animationTime)
    {
        for (int index = 0; index < m_NumRotations - 1; ++index)
        {
            if (animationTime < m_Rotations[index + 1].timeStamp)
                return index;
        }
        assert(0);
    }

    /* Gets the current index on mKeyScalings to interpolate to based on the
    current animation time */
    int GetScaleIndex(float animationTime)
    {
        for (int index = 0; index < m_NumScalings - 1; ++index)
        {
            if (animationTime < m_Scales[index + 1].timeStamp)
                return index;
        }
        assert(0);
    }

private:

    /*figures out which position keys to interpolate b/w and performs the interpolation
    and returns the translation matrix*/
    Mat4 InterpolatePosition(float animationTime)
    {
        if (1 == m_NumPositions)
            return Math::Translate(m_Positions[0].position);

        int last = GetPositionIndex(animationTime);
        int next = last + 1;
        float t = (animationTime - m_Positions[last].timeStamp) / (m_Positions[next].timeStamp - m_Positions[last].timeStamp);
        Vec3 finalPosition = Math::lerp(m_Positions[last].position, m_Positions[next].position, t);
        return Math::Translate(finalPosition);
    }

    /*figures out which rotations keys to interpolate b/w and performs the interpolation
    and returns the rotation matrix*/
    Mat4 InterpolateRotation(float animationTime)
    {
        if (1 == m_NumRotations)
            return Math::ToMatrix(Math::Normalize(m_Rotations[0].orientation));

        int last = GetRotationIndex(animationTime);
        int next = last + 1;
        float t = (animationTime - m_Rotations[last].timeStamp) / (m_Rotations[next].timeStamp - m_Rotations[last].timeStamp);
        const Quat finalRotation = Math::Slerp(m_Rotations[last].orientation, m_Rotations[next].orientation, t);
        return Math::ToMatrix(finalRotation);
    }

    /*figures out which scaling keys to interpolate b/w and performs the interpolation
    and returns the scale matrix*/
    Mat4 InterpolateScaling(float animationTime)
    {
        if (1 == m_NumScalings)
            return Math::Scale(m_Scales[0].scale);

        int last = GetScaleIndex(animationTime);
        int next = last + 1;
        float t = (animationTime - m_Scales[last].timeStamp) / (m_Scales[next].timeStamp - m_Scales[last].timeStamp);
        Vec3 finalScale = Math::lerp(m_Scales[last].scale, m_Scales[next].scale, t);
        return Math::Scale(finalScale);
    }

};

#endif // !Bone_hpp
