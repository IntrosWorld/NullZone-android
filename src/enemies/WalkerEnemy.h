class WalkerEnemy: public Enemy {
    private:
        AnimatedSprite sprite = AnimatedSprite(SPRITES::WALKER, 3, (int[]){4, 4, 4}, 10);
    public:
        WalkerEnemy(Vector2 pos) : Enemy(5, 20, 30, 1) {
            position = pos;
            speed = 280;
            sprite.scale = 5;
            sprite.refresh();
            sprite.play(0);
            state = IDLE;
            colliderOffset = {10.0f, 25.0f};
        }
    
    void update(float delta) {
        if (isAlive) {
            if (state == CHASING) {
                velocity = {player->position.x - position.x, player->position.y - position.y};    
                if (velocity.x > 0) sprite.flipH = false;
                else sprite.flipH = true;
        
                if (Vector2DistanceSqr(position, player->position) < 100) {
                    Vector2 del = Vector2Subtract(player->position, position);
                    player->takeKnockDamage(5, del);
                    knockback = Vector2Scale(del, -speed/4);
                }

                if (Vector2DistanceSqr(position, player->position) > 225000) {
                    state = IDLE;
                    sprite.play(0);
                }
            } else {
                velocity = lerp(velocity, Vector2Zero(), 10);
                if (Vector2DistanceSqr(position, player->position) < 144000) {
                    state = CHASING;
                    sprite.play(1);
                }
            }
        } else {
            speed = lerp(speed, 0, 4);
        }
        velocity = Vector2Normalize(velocity);
        velocity = Vector2Scale(velocity, speed);
            
        // velocity = Vector2Add(velocity, knockback);
            
        // collider = Rectangle{position.x - 10, position.y - 25, size.x, size.y};
        // collider = MapLoader.checkCollisions(collider, velocity);
        // position = Vector2{collider.x + 10, collider.y + 25};
    
        Enemy::update(delta);
        sprite.update();
    }
    
    void draw() const override {
        sprite.draw(position);
        if (justHit) {
            sprite.draw(position, WHITE);
        }
    }
    
    void death() override {
        sprite.playOnce(2);
    }
};
