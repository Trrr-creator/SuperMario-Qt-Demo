# -*- coding: utf-8 -*-
"""
Super Mario - Installer Resource Generator
Tr Studio

Generate pixel-art bitmap and icon resources for NSIS installer
"""

from PIL import Image, ImageDraw, ImageFont
import os

# NES style color palette
COLORS = {
    'sky_blue':        (92, 148, 252),
    'mario_red':       (181, 49, 32),
    'mario_skin':      (227, 157, 37),
    'mario_brown':     (107, 66, 12),
    'brick_brown':     (200, 76, 12),
    'brick_dark':      (139, 69, 19),
    'pipe_green':      (0, 168, 0),
    'pipe_dark':       (0, 100, 0),
    'question_yellow': (248, 184, 0),
    'question_dark':   (200, 112, 0),
    'white':           (255, 255, 255),
    'black':           (0, 0, 0),
    'ground_brown':    (200, 76, 12),
    'coin_yellow':     (255, 215, 0),
    'green_hill':      (0, 160, 0),
}

def draw_mario_small(draw, x, y, pixel_size=2):
    """Draw small Mario (16x16 grid)"""
    mario_data = [
        [0,0,0,0,0,2,2,2,2,2,0,0,0,0,0,0],
        [0,0,0,0,2,2,2,2,2,2,2,2,2,0,0,0],
        [0,0,0,0,4,4,4,3,3,8,3,0,0,0,0,0],
        [0,0,0,4,3,4,3,3,3,8,3,3,3,0,0,0],
        [0,0,0,4,3,4,4,3,3,3,8,3,3,3,0,0],
        [0,0,0,4,4,3,3,3,3,8,8,8,8,0,0,0],
        [0,0,0,0,0,3,3,3,3,3,3,3,0,0,0,0],
        [0,0,0,0,2,2,2,2,2,2,0,0,0,0,0,0],
        [0,0,0,2,2,2,2,2,2,2,2,0,0,0,0,0],
        [0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0],
        [0,0,3,3,2,2,2,2,2,2,3,3,0,0,0,0],
        [0,0,3,3,3,2,2,2,2,3,3,3,0,0,0,0],
        [0,0,3,3,3,3,2,2,3,3,3,3,0,0,0,0],
        [0,0,0,3,3,3,0,0,3,3,3,0,0,0,0,0],
        [0,0,0,4,4,4,0,0,4,4,4,0,0,0,0,0],
        [0,0,4,4,4,4,0,0,4,4,4,4,0,0,0,0],
    ]
    
    color_map = {
        0: None,
        2: COLORS['mario_red'],
        3: COLORS['mario_brown'],
        4: COLORS['mario_skin'],
        8: COLORS['black'],
    }
    
    for row_idx, row in enumerate(mario_data):
        for col_idx, pixel in enumerate(row):
            if pixel != 0:
                color = color_map.get(pixel)
                if color:
                    px = x + col_idx * pixel_size
                    py = y + row_idx * pixel_size
                    draw.rectangle([px, py, px + pixel_size - 1, py + pixel_size - 1], fill=color)

def draw_pipe(draw, x, y, width=32, height=64):
    """Draw pipe"""
    pipe_head_h = 12
    
    draw.rectangle([x, y + pipe_head_h, x + width - 1, y + height - 1], 
                   fill=COLORS['pipe_green'], outline=COLORS['pipe_dark'])
    draw.rectangle([x - 2, y, x + width + 1, y + pipe_head_h - 1], 
                   fill=COLORS['pipe_green'], outline=COLORS['pipe_dark'])
    draw.rectangle([x + 2, y + 2, x + 4, y + height - 2], fill=(0, 200, 0))

def draw_question_block(draw, x, y, size=32):
    """Draw question mark block"""
    draw.rectangle([x, y, x + size - 1, y + size - 1], 
                   fill=COLORS['question_yellow'], outline=COLORS['question_dark'])
    draw.rectangle([x + 2, y + 2, x + size - 3, y + size - 3], outline=COLORS['white'])
    draw.text((x + size//2 - 4, y + 4), "?", fill=COLORS['white'])

def draw_brick_block(draw, x, y, size=32):
    """Draw brick block"""
    draw.rectangle([x, y, x + size - 1, y + size - 1], 
                   fill=COLORS['brick_brown'], outline=COLORS['brick_dark'])
    draw.line([x + size//2, y + 1, x + size//2, y + size - 1], fill=COLORS['brick_dark'])
    draw.line([x + 1, y + size//2, x + size - 1, y + size//2], fill=COLORS['brick_dark'])

def draw_coin(draw, x, y, size=16):
    """Draw coin"""
    draw.ellipse([x, y, x + size - 1, y + size - 1], 
                 fill=COLORS['coin_yellow'], outline=(200, 150, 0))
    draw.text((x + size//2 - 3, y + 2), "$", fill=COLORS['white'])

def create_welcome_bmp():
    """Generate welcome page image (164x314)"""
    img = Image.new('RGB', (164, 314), COLORS['sky_blue'])
    draw = ImageDraw.Draw(img)
    
    # Ground
    draw.rectangle([0, 250, 163, 313], fill=COLORS['ground_brown'])
    draw.rectangle([0, 250, 163, 252], fill=COLORS['brick_dark'])
    
    # Ground bricks
    for bx in range(0, 164, 32):
        draw.rectangle([bx, 254, bx + 30, 284], fill=COLORS['brick_brown'], outline=COLORS['brick_dark'])
        draw.rectangle([bx, 286, bx + 30, 313], fill=COLORS['brick_brown'], outline=COLORS['brick_dark'])
    
    # Pipe
    draw_pipe(draw, 20, 186, 32, 64)
    
    # Question blocks
    draw_question_block(draw, 70, 190)
    draw_question_block(draw, 102, 190)
    
    # Mario
    draw_mario_small(draw, 60, 218, pixel_size=2)
    
    # Clouds
    for cx, cy in [(30, 30), (110, 60), (60, 80)]:
        draw.ellipse([cx, cy, cx + 40, cy + 16], fill=COLORS['white'])
        draw.ellipse([cx + 10, cy - 8, cx + 30, cy + 10], fill=COLORS['white'])
    
    img.save('installer/bmp/welcome.bmp', 'BMP')
    print("[OK] Generated welcome.bmp")

def create_header_bmp():
    """Generate header image (150x57)"""
    img = Image.new('RGB', (150, 57), COLORS['mario_red'])
    draw = ImageDraw.Draw(img)
    
    # Border
    draw.rectangle([0, 0, 149, 56], outline=COLORS['question_yellow'])
    draw.rectangle([2, 2, 147, 54], outline=COLORS['question_yellow'])
    
    # Text
    try:
        font = ImageFont.truetype("arial.ttf", 20)
    except:
        font = ImageFont.load_default()
    
    draw.text((15, 5), "SUPER", fill=COLORS['white'], font=font)
    draw.text((15, 30), "MARIO", fill=COLORS['question_yellow'], font=font)
    
    img.save('installer/bmp/header.bmp', 'BMP')
    print("[OK] Generated header.bmp")

def create_sidebar_bmp():
    """Generate sidebar image (164x314) - game scene"""
    img = Image.new('RGB', (164, 314), COLORS['sky_blue'])
    draw = ImageDraw.Draw(img)
    
    # Ground
    draw.rectangle([0, 250, 163, 313], fill=COLORS['ground_brown'])
    draw.rectangle([0, 250, 163, 252], fill=COLORS['brick_dark'])
    
    # Ground bricks
    for bx in range(0, 164, 32):
        draw.rectangle([bx, 254, bx + 30, 284], fill=COLORS['brick_brown'], outline=COLORS['brick_dark'])
        draw.rectangle([bx, 286, bx + 30, 313], fill=COLORS['brick_brown'], outline=COLORS['brick_dark'])
    
    # Question blocks
    draw_question_block(draw, 30, 150)
    draw_question_block(draw, 62, 150)
    draw_question_block(draw, 94, 150)
    
    # Hard blocks
    draw_brick_block(draw, 10, 190)
    draw_brick_block(draw, 42, 190)
    draw_brick_block(draw, 74, 190)
    
    # Pipe
    draw_pipe(draw, 120, 186, 32, 64)
    
    # Mario
    draw_mario_small(draw, 50, 218, pixel_size=2)
    
    # Goomba
    draw.ellipse([90, 228, 116, 248], fill=COLORS['mario_brown'])
    draw.ellipse([94, 232, 100, 238], fill=COLORS['white'])
    draw.ellipse([106, 232, 112, 238], fill=COLORS['white'])
    draw.ellipse([96, 234, 98, 236], fill=COLORS['black'])
    draw.ellipse([108, 234, 110, 236], fill=COLORS['black'])
    draw.rectangle([92, 248, 100, 252], fill=COLORS['mario_brown'])
    draw.rectangle([108, 248, 116, 252], fill=COLORS['mario_brown'])
    
    # Coins
    draw_coin(draw, 20, 160)
    draw_coin(draw, 52, 160)
    draw_coin(draw, 84, 160)
    
    # Clouds
    for cx, cy in [(10, 20), (80, 40), (130, 30)]:
        draw.ellipse([cx, cy, cx + 30, cy + 12], fill=COLORS['white'])
        draw.ellipse([cx + 8, cy - 6, cx + 22, cy + 8], fill=COLORS['white'])
    
    # Green hills
    draw.ellipse([0, 230, 60, 260], fill=COLORS['green_hill'])
    draw.ellipse([100, 220, 160, 255], fill=COLORS['green_hill'])
    
    # Version
    draw.text((5, 5), "v0.3", fill=COLORS['white'])
    
    img.save('installer/bmp/sidebar.bmp', 'BMP')
    print("[OK] Generated sidebar.bmp")

def create_install_ico():
    """Generate install icon (32x32)"""
    img = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    
    # Mario head
    draw.rectangle([8, 2, 24, 10], fill=COLORS['mario_red'])
    draw.rectangle([8, 10, 24, 20], fill=COLORS['mario_skin'])
    draw.rectangle([12, 14, 14, 16], fill=COLORS['black'])
    draw.rectangle([18, 14, 20, 16], fill=COLORS['black'])
    draw.rectangle([6, 8, 26, 10], fill=COLORS['mario_red'])
    draw.rectangle([10, 20, 22, 30], fill=COLORS['mario_red'])
    
    img.save('installer/icons/install.ico', format='ICO', sizes=[(32, 32)])
    print("[OK] Generated install.ico")

def create_uninstall_ico():
    """Generate uninstall icon (32x32)"""
    img = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    
    # Pipe icon
    draw.rectangle([8, 12, 24, 30], fill=COLORS['pipe_green'], outline=COLORS['pipe_dark'])
    draw.rectangle([6, 6, 26, 14], fill=COLORS['pipe_green'], outline=COLORS['pipe_dark'])
    draw.rectangle([10, 14, 12, 28], fill=(0, 200, 0))
    
    # X mark
    draw.line([14, 18, 18, 22], fill=COLORS['white'], width=2)
    draw.line([18, 18, 14, 22], fill=COLORS['white'], width=2)
    
    img.save('installer/icons/uninstall.ico', format='ICO', sizes=[(32, 32)])
    print("[OK] Generated uninstall.ico")

def main():
    """Main function"""
    print("=" * 50)
    print("  Super Mario - Installer Resource Generator")
    print("  Tr Studio")
    print("=" * 50)
    print()
    
    # Create directories
    os.makedirs('installer/bmp', exist_ok=True)
    os.makedirs('installer/icons', exist_ok=True)
    
    # Generate resources
    create_welcome_bmp()
    create_header_bmp()
    create_sidebar_bmp()
    create_install_ico()
    create_uninstall_ico()
    
    print()
    print("=" * 50)
    print("  All resources generated successfully!")
    print("=" * 50)

if __name__ == '__main__':
    main()