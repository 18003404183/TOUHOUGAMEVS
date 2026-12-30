#pragma once
#include"Entity.h"
#include"Image.h"
#include"Animation.h"
#include"GameContext.h"
#include"Collider.h"
#include"ColliderManager.h"
#include"Emitter.h"
#include"Danmaku.h"
#include"IInput.h"

class Player : public Entity
{
public:
    Player() = delete;
    ~Player()
    {
        if (collider_)
        {
            ColliderManager::get_instance()->destroy_collider(collider_);
            collider_ = nullptr;
        }
    }

    Player(glm::vec2 pos, glm::vec2 vel, int hp, const Animation& animation, Collider* collider,DanmakuPool* player_bullet)
        : Entity(EntityType::Player),
        player_animation_(animation),
        collider_(collider),
        player_bullet_(player_bullet)
    {
        position_ = pos;
        velocity_ = vel;
        active_ = true;
        hp_ = hp;
        this->player_animation_ = animation;
        entity_type_ = EntityType::Player;
        collider_->set_on_collide([this](Collider* other)
        {
            alive_ = false;
            this->collider_->set_active(false);
            std::cout << "die" << std::endl;

        });
        collider_->set_owner(this);
    }

    Player(glm::vec2 pos, glm::vec2 vel, int hp) : Entity(EntityType::Player)
    {
        position_ = pos;
        velocity_ = vel;
        active_ = true;
        hp_ = hp;
        entity_type_ = EntityType::Player;
    }

    Player(PlayerContext pc) : Entity(EntityType::Player)
    {
        active_ = pc.active;
        hp_ = pc.hp;
        position_ = pc.position;
        velocity_ = pc.velocity;
        alive_ = pc.is_alive;
        this->entity_type_ = EntityType::Player;
    }

    Player(const Player& other) = delete;
    Player& operator=(const Player& other) = delete;

    void update(float delta_time) override;
    void render(SDLRender& renderer) const override;

    bool is_alive() const;
    void set_alive(bool alive);
    void set_hp(int hp);
    int get_hp() const;
    void set_animation(Animation animation);
    const Animation& get_animation() const;
    void set_collider(Collider* collider);
    void handle_input();
    bool get_low_speed();
    void add_emitter(std::unique_ptr<Emitter> emitter);
    void set_bullet_pool(DanmakuPool* player_bullet);
    const Collider* get_collider() const;

private:
    bool alive_ = true;
    int hp_ = 100;
    bool is_low_speed_ = false;
    int shoot_cooldown_ = 0;

    Animation player_animation_;
    Collider* collider_ = nullptr;
    DanmakuPool* player_bullet_ = nullptr;
    std::vector<std::unique_ptr<Emitter>> emitters_;
};