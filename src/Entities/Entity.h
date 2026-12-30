// 为了方便统一管理 不再将entity作为基本对象 其现在准备拥有可渲染性与可更新性 简化架构。26.12.22

#pragma once
#include "includes.h"
#include "IRenderable.h"
#include "IUpdateable.h" 

enum class EntityType : uint8_t
{
    Default = 0,
    Player,
    Enemy,
    Danmaku
};

class Entity : public IRenderable, public IUpdateable
{
protected:
    explicit Entity(EntityType type) : entity_type_(type){};
    glm::vec2 position_{0, 0};
    glm::vec2 velocity_{0, 0};
    bool active_ = true;
    EntityType entity_type_ = EntityType::Default;

public:
    void set_active(bool active) { this->active_ = active; }
    bool is_active() const { return this->active_; }
    EntityType get_entity_type() const { return entity_type_; }
    virtual ~Entity() = default;
    glm::vec2 get_position() const { return this->position_; }
    const glm::vec2* get_position_ptr() const { return &position_; }
    void set_position(const glm::vec2& new_position) { this->position_ = new_position; }
    glm::vec2 get_velocity() const { return this->velocity_; }
    void set_velocity(const glm::vec2& new_velocity) { this->velocity_ = new_velocity; }
};