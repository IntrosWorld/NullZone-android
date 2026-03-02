# NullZone Game - Refactoring Architecture Specification

## Current Architecture (Problems)

```mermaid
flowchart TB
    subgraph "game.h - Current Problematic Structure"
        direction TB
        G["globals.h"]
        G -->|"extern"| P["Player"]
        G -->|"extern"| E["Enemy"]
        G -->|"extern"| B["bullets vector"]
        G -->|"extern"| C["collectibles vector"]
        
        P -->|"iterates all"| B
        E -->|"iterates all"| B
        
        G -->|"includes"| GL["Gun.h"]
        G -->|"includes"| EN["Enemy.h"]
        G -->|"includes"| PL["Player.h"]
        
        EN -->|"includes"| G
        PL -->|"includes"| G
        
        G -->|"includes"| MP["mapLoader.h"]
        MP -->|"includes"| PG["proceduralGenerator.h"]
    end
    
    style G fill:#ff6b6b
    style P fill:#feca57
    style E fill:#feca57
```

**Key Issues:**
1. Circular dependencies (game.h → Enemy.h → game.h)
2. Global state scattered across headers
3. No object pooling - O(n) erase operations
4. Every entity iterates all bullets each frame

---

## Proposed Architecture - Phase 1

```mermaid
flowchart TB
    subgraph "Core Modules"
        direction LR
        
        subgraph "Engine Layer"
            R["Raylib Core"]
            K["Keyboard/Mouse"]
            A["Audio Device"]
        end
        
        subgraph "Constants & Config"
            C["constants.h<br/>- Game settings<br/>- Weapon stats<br/>- Entity limits"]
        end
        
        subgraph "Core Systems"
            WS["Window System"]
            SM["Sound Manager"]
            SP["Sprite Manager"]
        end
        
        subgraph "Game Systems"
            GM["Game Manager<br/>- Scene management<br/>- Level loading<br/>- Update loop"]
            CM["Collision Manager<br/>- Spatial grid<br/>- Raycasting"]
            PM["Pool Manager<br/>- Bullet pool<br/>- Particle pool<br/>- Entity pool"]
        end
        
        subgraph "Entities"
            PL["Player"]
            EN["Enemy System<br/>- Walker<br/>- Shooter<br/>- Boom"]
            BU["Bullet System"]
            EX["Explosives"]
            CO["Collectibles"]
            AL["Allies"]
        end
        
        subgraph "World"
            MP["Map Loader<br/>- Tile system<br/>- Procedural gen<br/>- Minimap"]
            CA["Camera System"]
            PT["Particles"]
        end
    end
    
    R --> K
    R --> A
    R --> WS
    WS --> SM
    WS --> SP
    C --> GM
    GM --> CM
    GM --> PM
    CM --> MP
    PM --> BU
    PM --> EN
    PM --> EX
    PM --> PT
    GM --> PL
    GM --> EN
    GM --> CO
    GM --> AL
    PL --> MP
    EN --> MP
    PL --> CA
    EN --> CA
    CO --> MP
    AL --> MP
```

---

## Object Pool Architecture

```mermaid
classDiagram
    class ObjectPool~T~ {
        +vector~T~ objects
        +vector~size_t~ freeIndices
        +size_t maxSize
        +acquire() T*
        +release(T* obj)
        +updateAll(func)
        +drawAll(func)
    }
    
    class BulletPool {
        +Bullet* acquire(Vector2 pos, float angle, gunType type)
        +updateActive(float delta)
        +checkCollisions(spatialGrid)
        +drawActive()
    }
    
    class ParticlePool {
        +Particle* spawn(Vector2 pos, Vector2 vel)
        +updateActive(float delta)
        +drawActive()
    }
    
    class EnemyPool {
        +Enemy* spawn(type, position)
        +updateInFrustum(cameraRect)
        +checkPlayerInSight()
    }
    
    ObjectPool <|-- BulletPool
    ObjectPool <|-- ParticlePool
    ObjectPool <|-- EnemyPool
```

---

## Spatial Partitioning - Collision Grid

```mermaid
flowchart LR
    subgraph "Current: O(n²) Collision"
        E1["Enemy 1"]
        E2["Enemy 2"]
        E3["Enemy 3"]
        E4["Enemy N"]
        B1["Bullet 1"]
        B2["Bullet 2"]
        
        E1 -->|"check all"| B1
        E1 -->|"check all"| B2
        E2 -->|"check all"| B1
        E2 -->|"check all"| B2
        E3 -->|"check all"| B1
        E3 -->|"check all"| B2
    end
    
    subgraph "Proposed: O(1) Grid Lookup"
        direction TB
        G["Spatial Grid<br/>Cell Size: 96px"]
        G -->|"insert"| C1["Cell [0,0]<br/>Entities: E1,B1"]
        G -->|"insert"| C2["Cell [1,0]<br/>Entities: E2,B2"]
        G -->|"insert"| C3["Cell [2,1]<br/>Entities: E3"]
        
        C1 -->|"nearby check"| E1
        C2 -->|"nearby check"| E2
    end
```

---

## Phase 1 Implementation Structure

```mermaid
flowchart TB
    subgraph "New File Structure"
        direction TB
        
        H["Headers (src/)"]
        H --> CP["constants.h<br/>Game-wide constants"]
        H --> PO["pool.h<br/>Object pool templates"]
        H --> SP["spatial.h<br/>Spatial partitioning"]
        H --> GM["gameManager.h<br/>Scene controller"]
        H --> CM["collisionManager.h<br/>Unified collision"]
        
        CPP["Implementation (src/)"]
        CPP --> GC["constants.cpp"]
        CPP --> PO2["pool.cpp"]
        CPP --> SP2["spatial.cpp"]
        CPP --> GM2["gameManager.cpp"]
        CPP --> CM2["collisionManager.cpp"]
    end
    
    subgraph "Modified Files"
        direction LR
        M1["game.h - Remove globals<br/>Keep shader refs only"]
        M2["game.cpp - Move inline funcs"]
        M3["Player.h - Remove externs<br/>Use injected dependencies"]
        M4["Enemy.h - Remove externs<br/>Use injected dependencies"]
        M5["Bullet.h - Convert to pool"]
    end
```

---

## Key Performance Improvements

| Current Issue | Proposed Solution | Expected Gain |
|--------------|------------------|---------------|
| Bullet collision O(n×m) | Spatial grid lookup | 90%+ faster |
| Vector erase O(n) | Object pool with free list | 95%+ faster |
| All enemies update | Frustum culling + distance LOD | 50%+ faster |
| No particle pooling | Dynamic particle pool | 80%+ faster |
| Global state coupling | Dependency injection | Better maintainability |

---

## Module Dependency Graph (Target)

```mermaid
flowchart TB
    subgraph "Low Level"
        C["constants.h"]
        R["Raylib"]
    end
    
    subgraph "Core"
        K["keyboard.h"]
        A["audio.h"] 
        G["graphics.h"]
    end
    
    subgraph "Engine"
        P["pool.h - Object pools"]
        S["spatial.h - Grid system"]
        M["memory.h - Allocators"]
    end
    
    subgraph "Game"
        GM["gameManager.h"]
        CM["collisionManager.h"]
        IM["inputManager.h"]
    end
    
    subgraph "Entities"
        PL["player.h"]
        EN["enemy.h"]
        BU["bullet.h"]
    end
    
    subgraph "World"
        MP["mapLoader.h"]
        CA["camera.h"]
        PT["particleSystem.h"]
    end
    
    C --> K
    C --> A
    C --> G
    K --> P
    A --> P
    G --> P
    P --> GM
    P --> CM
    P --> IM
    S --> CM
    M --> S
    GM --> PL
    GM --> EN
    GM --> BU
    CM --> PL
    CM --> EN
    CM --> BU
    IM --> PL
    PL --> MP
    PL --> CA
    EN --> MP
    EN --> CA
    BU --> MP
    PT --> GM
```

---

## Implementation Priority

1. **Week 1: Foundation**
   - Create constants.h with all magic numbers
   - Implement basic ObjectPool template
   - Remove circular dependencies

2. **Week 2: Memory**
   - Convert bullets to object pool
   - Convert particles to object pool  
   - Convert explosives to object pool

3. **Week 3: Performance**
   - Implement spatial grid
   - Add frustum culling
   - Optimize collision checks

4. **Week 4: Polish**
   - Refactor render pipeline
   - Add config file support
   - Code documentation
