#include "Player.h"
#include "SpriteRenderer.h"
#include <QPainter>

Player::Player()
    : m_x(START_X)
    , m_y(START_Y)
    , m_velocityY(0)
    , m_isOnGround(true)
    , m_moveLeft(false)
    , m_moveRight(false)
    , m_currentWidth(SMALL_WIDTH)
    , m_currentHeight(SMALL_HEIGHT)
    , m_drawWidth(SMALL_WIDTH)
    , m_drawHeight(SMALL_HEIGHT)
    , m_squashFrames(0)
    , m_isBig(false)
    , m_growTimer(0)
    , m_invincibleTimer(0)
    , m_walkFrame(0)
    , m_walkTimer(0)
    , m_facingRight(true)
{
}

void Player::draw(QPainter *painter, int cameraX)
{
    // 无敌闪烁效果
    if (m_invincibleTimer > 0) {
        if ((m_invincibleTimer / 4) % 2 == 0) return;
    }

    // 变大闪烁效果
    if (m_growTimer > 0) {
        if ((m_growTimer / 4) % 2 == 0) {
            SpriteRenderer::instance().drawSmallMario(painter, m_x - cameraX, m_y, 0, !m_facingRight);
            return;
        }
    }

    int drawX = m_x - cameraX;
    int drawY = m_y;

    bool flipX = !m_facingRight;

    if (m_isBig) {
        if (!m_isOnGround) {
            SpriteRenderer::instance().drawBigMarioJump(painter, drawX, drawY, flipX);
        } else {
            SpriteRenderer::instance().drawBigMario(painter, drawX, drawY, m_walkFrame, flipX);
        }
    } else {
        if (!m_isOnGround) {
            SpriteRenderer::instance().drawSmallMarioJump(painter, drawX, drawY, flipX);
        } else {
            SpriteRenderer::instance().drawSmallMario(painter, drawX, drawY, m_walkFrame, flipX);
        }
    }
}

void Player::update()
{
    if (m_moveLeft) {
        m_x -= SPEED;
        m_facingRight = false;
    }
    if (m_moveRight) {
        m_x += SPEED;
        m_facingRight = true;
    }

    // 行走动画
    if (m_moveLeft || m_moveRight) {
        m_walkTimer++;
        if (m_walkTimer >= 8) {
            m_walkTimer = 0;
            m_walkFrame = (m_walkFrame + 1) % 3;
        }
    } else {
        m_walkFrame = 0;
        m_walkTimer = 0;
    }

    if (!m_isOnGround) {
        m_velocityY += GRAVITY;
    }
    m_y += static_cast<int>(m_velocityY);

    // 更新无敌时间
    if (m_invincibleTimer > 0) {
        m_invincibleTimer--;
    }

    // 更新变大动画
    if (m_growTimer > 0) {
        m_growTimer--;
    }
}

void Player::setMoveLeft(bool pressed)
{
    m_moveLeft = pressed;
}

void Player::setMoveRight(bool pressed)
{
    m_moveRight = pressed;
}

void Player::jump()
{
    if (m_isOnGround) {
        m_velocityY = JUMP_FORCE;
        m_isOnGround = false;
        m_squashFrames = 0;
    }
}

QRect Player::rect() const
{
    return QRect(m_x, m_y, m_currentWidth, m_currentHeight);
}

bool Player::onGround() const
{
    return m_isOnGround;
}

int Player::x() const
{
    return m_x;
}

int Player::y() const
{
    return m_y;
}

int Player::width() const
{
    return m_currentWidth;
}

int Player::height() const
{
    return m_currentHeight;
}

double Player::velocityY() const
{
    return m_velocityY;
}

void Player::setX(int x)
{
    m_x = x;
}

void Player::setY(int y)
{
    m_y = y;
}

void Player::setVelocityY(double vy)
{
    m_velocityY = vy;
}

void Player::setOnGround(bool onGround)
{
    if (!m_isOnGround && onGround) {
        m_squashFrames = SQUASH_DURATION;
    }
    m_isOnGround = onGround;
}

void Player::reset()
{
    m_x = START_X;
    m_y = START_Y;
    m_velocityY = 0;
    m_isOnGround = true;
    m_squashFrames = 0;
    m_isBig = false;
    m_growTimer = 0;
    m_invincibleTimer = 0;
    m_currentWidth = SMALL_WIDTH;
    m_currentHeight = SMALL_HEIGHT;
    m_drawWidth = SMALL_WIDTH;
    m_drawHeight = SMALL_HEIGHT;
    m_walkFrame = 0;
    m_walkTimer = 0;
    m_facingRight = true;
}

void Player::grow()
{
    if (!m_isBig) {
        m_isBig = true;
        m_currentWidth = BIG_WIDTH;
        m_currentHeight = BIG_HEIGHT;
        m_drawWidth = BIG_WIDTH;
        m_drawHeight = BIG_HEIGHT;
        m_growTimer = GROW_ANIMATION;
        m_y -= (BIG_HEIGHT - SMALL_HEIGHT);
    }
}

void Player::hurt()
{
    if (m_invincibleTimer > 0) return;

    if (m_isBig) {
        m_isBig = false;
        m_currentWidth = SMALL_WIDTH;
        m_currentHeight = SMALL_HEIGHT;
        m_drawWidth = SMALL_WIDTH;
        m_drawHeight = SMALL_HEIGHT;
        m_y += (BIG_HEIGHT - SMALL_HEIGHT);
        m_invincibleTimer = INVINCIBLE_DURATION;
    }
}

bool Player::isBig() const
{
    return m_isBig;
}

bool Player::isInvincible() const
{
    return m_invincibleTimer > 0;
}