#pragma once

/*
** Wall : un type de mur (texture, porte, destructible, sons, animations).
**
**   #wall:
**   :char:D:                         caractère dans la map
**   :texture:assets/walls/door.jpg:  texture du mur / de la porte
**   :text_sp_x:... :text_sp_y:...    découpe de la texture en frames (voir plus bas)
**   :closed_rect:1-1,2-2:            état fermé : du point (x1,y1) au point (x2,y2), indices
**                                    à partir de 1 dans text_sp_x (1re ligne) / text_sp_y
**   :hit_texture:... :hit_sp_x:... :hit_sp_y:...   surcouche (impacts) jouée quand on tire
**   :HIT_SD: :OPEN_SD: :BREAK_SD:    sons (BREAK_SD optionnel, sinon HIT_SD)
**   :is_destructible:true: :is_door:true: :hp:70: :default:false:
**   :OPEN_TIME:1.0: :HIT_TIME:0.25: :BREAK_TIME:0.5:   durées des animations (secondes)
**   :HEIGHT:0:       hauteur du mur en unités monde (0 = illimité). Au-dessus, le mur
**                    `default:true` est affiché : une porte n'est donc pas empilée.
**   :TEX_HEIGHT:0:   hauteur monde d'une répétition de texture (0 = auto, sans déformation)
**
** Découpe sp_x / sp_y : liste de nombres séparés par ','.
**   - nombre PAIR de valeurs   -> paires (début, fin)      "13,243,293,521" = [13..243][293..521]
**   - nombre IMPAIR de valeurs -> bornes consécutives      "0,115,225"      = [0..115][115..225]
**   - préfixe 'p' ou 'b' pour forcer paires / bornes       "b0,125,255"
**   - sp_x accepte une liste par ligne séparées par '|' (sinon la même pour toutes les lignes)
** Les frames sont lues ligne par ligne (gauche->droite, haut->bas).
*/

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <algorithm>
#include <optional>
#include <string>
#include <utility>
#include <vector>

struct WallFrame {
    const sf::Texture* tex = nullptr;
    sf::IntRect rect;
};

class Wall {
  public:
    Wall(const std::vector<std::string>& content, bool isDebug);
    Wall(const Wall&) = delete;
    Wall& operator=(const Wall&) = delete;

    char getChar() const {
        return _char;
    }
    bool isDefault() const {
        return _isDefault;
    }
    bool isDestructible() const {
        return _isDestructible;
    }
    bool isDoor() const {
        return _isDoor;
    }
    int getHp() const {
        return hp;
    }
    bool hasHitOverlay() const {
        return _hitTxt.has_value() && !_hitCells.empty();
    }

    float getOpenDuration() const {
        return _openDuration;
    }
    float getHitDuration() const {
        return _hitDuration;
    }
    float getBreakDuration() const {
        return _breakDuration;
    }
    float getTexWorldHeight() const {
        return _texWorldHeight;
    }
    float getHeight() const {
        return _height;
    }
    void setOpenDuration(float s) {
        _openDuration = std::max(0.01f, s);
    }
    void setHitDuration(float s) {
        _hitDuration = std::max(0.01f, s);
    }
    void setBreakDuration(float s) {
        _breakDuration = std::max(0.01f, s);
    }
    void setTexWorldHeight(float h) {
        _texWorldHeight = std::max(0.f, h);
    }
    void setHeight(float h) {
        _height = std::max(0.f, h);
    }

    WallFrame baseFrame() const;
    WallFrame openFrame(float progress) const;
    WallFrame hitFrame(float progress) const;
    void playHit();
    void playOpen();
    void playBreak();
    void setVolume(float v);

    const std::vector<sf::IntRect>& getTextCells() const {
        return _textCells;
    }
    const std::vector<sf::IntRect>& getHitCells() const {
        return _hitCells;
    }
    const std::optional<sf::IntRect>& getClosedRect() const {
        return _closedRect;
    }

  private:
    void applyOption(const std::string& key, const std::string& value, bool isDebug);
    void buildCells(bool isDebug);

    char _char = '\0';
    sf::Texture _texture;
    std::optional<sf::Texture> _hitTxt;
    std::vector<std::string> _textSp_x, _hitSp_x;
    std::string _textSp_y, _hitSp_y;
    std::string _closedRectRaw;
    std::vector<sf::IntRect> _textCells;
    std::vector<sf::IntRect> _hitCells;
    std::optional<sf::IntRect> _closedRect;
    std::optional<sf::SoundBuffer> _hitBf;
    std::optional<sf::Sound> _hitSd;
    std::optional<sf::SoundBuffer> _openBf;
    std::optional<sf::Sound> _openSd;
    std::optional<sf::SoundBuffer> _breakBf;
    std::optional<sf::Sound> _breakSd;
    bool _isDefault = false;
    bool _isDestructible = false;
    bool _isDoor = false;
    int hp = 50;
    float _openDuration = 1.0f;
    float _hitDuration = 0.25f;
    float _breakDuration = 0.5f;
    float _texWorldHeight = 0.f;
    float _height = 0.f;
};
