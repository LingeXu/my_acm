#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Build the 位运算与博弈论 talk deck (18 slides, 16:9, Chinese)."""

from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR, MSO_AUTO_SIZE
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.dml import MSO_LINE_DASH_STYLE
from pptx.oxml.ns import qn
from lxml import etree
import re

# -----------------------------------------------------------------------------
# Design tokens
# -----------------------------------------------------------------------------
SW, SH = 13.333, 7.5
L, R = 0.7, 12.633
CW = R - L

NAVY = RGBColor(0x0F, 0x27, 0x44)
NAVY_2 = RGBColor(0x17, 0x3A, 0x60)
NAVY_3 = RGBColor(0x24, 0x4B, 0x73)
INK = RGBColor(0x1B, 0x27, 0x39)
MUTED = RGBColor(0x60, 0x6E, 0x80)
SUBTLE = RGBColor(0x8B, 0x98, 0xA9)
WHITE = RGBColor(0xFF, 0xFF, 0xFF)
BG = RGBColor(0xF6, 0xF8, 0xFB)
CARD = RGBColor(0xFF, 0xFF, 0xFF)
CARD_TINT = RGBColor(0xEF, 0xF4, 0xFA)
BORDER = RGBColor(0xDD, 0xE5, 0xEF)
ORANGE = RGBColor(0xF2, 0x8C, 0x28)
ORANGE_DARK = RGBColor(0xC9, 0x64, 0x0D)
ORANGE_LIGHT = RGBColor(0xFD, 0xEC, 0xD8)
ORANGE_PALE = RGBColor(0xFF, 0xF5, 0xE8)
BLUE = RGBColor(0x2C, 0x68, 0xA8)
BLUE_LIGHT = RGBColor(0xE7, 0xF0, 0xFB)
GREEN = RGBColor(0x1D, 0x84, 0x65)
GREEN_LIGHT = RGBColor(0xE6, 0xF4, 0xEE)
RED = RGBColor(0xB9, 0x45, 0x38)
YELLOW = RGBColor(0xB5, 0x84, 0x00)
YELLOW_LIGHT = RGBColor(0xFF, 0xF5, 0xCC)
PURPLE = RGBColor(0x6B, 0x50, 0x95)
CODE_BG = RGBColor(0x0C, 0x20, 0x36)
CODE_TEXT = RGBColor(0xE8, 0xF0, 0xF8)
CODE_DIM = RGBColor(0x7F, 0x9C, 0xB8)
CODE_COMMENT = RGBColor(0x82, 0xAA, 0xC7)
CODE_KW = RGBColor(0x8F, 0xC5, 0xFF)
CODE_NUM = RGBColor(0xFF, 0xB6, 0x6B)
CODE_STR = RGBColor(0xB5, 0xE0, 0x92)

FONT = "PingFang SC"
MONO = "Menlo"

# -----------------------------------------------------------------------------
# Basic helpers
# -----------------------------------------------------------------------------


def solid(slide, color):
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = color


def style_run(run, size=14, color=INK, bold=False, font=FONT, ea_font=None, italic=False):
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.italic = italic
    run.font.color.rgb = color
    run.font.name = font
    rPr = run._r.get_or_add_rPr()
    latin = rPr.find(qn("a:latin"))
    if ea_font is None:
        ea_font = font
    ea = rPr.find(qn("a:ea"))
    if ea is None:
        ea = rPr.makeelement(qn("a:ea"), {"typeface": ea_font})
        if latin is not None:
            latin.addnext(ea)
        else:
            rPr.append(ea)
    else:
        ea.set("typeface", ea_font)
    cs = rPr.find(qn("a:cs"))
    if cs is None:
        cs = rPr.makeelement(qn("a:cs"), {"typeface": ea_font})
        ea.addnext(cs)
    else:
        cs.set("typeface", ea_font)


def add_tf(slide, x, y, w, h, margins=(0, 0, 0, 0), anchor=MSO_ANCHOR.TOP,
           wrap=True, font=FONT, ea_font=None):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = wrap
    tf.auto_size = MSO_AUTO_SIZE.NONE
    tf.vertical_anchor = anchor
    tf.margin_left = Inches(margins[0])
    tf.margin_top = Inches(margins[1])
    tf.margin_right = Inches(margins[2])
    tf.margin_bottom = Inches(margins[3])
    # Set default run properties on the paragraph, so empty paragraphs and
    # field-added runs inherit the right typefaces as well.
    pPr = tf.paragraphs[0]._p.get_or_add_pPr()
    defRPr = pPr.makeelement(qn("a:defRPr"), {})
    ea = defRPr.makeelement(qn("a:ea"), {"typeface": ea_font or font})
    cs = defRPr.makeelement(qn("a:cs"), {"typeface": ea_font or font})
    defRPr.append(ea)
    defRPr.append(cs)
    pPr.append(defRPr)
    return tf


def p_add(p, parts, size=14, color=INK, bold=False, font=FONT, ea_font=None,
          italic=False, bullet=None, bullet_color=ORANGE, indent=0.26,
          align=PP_ALIGN.LEFT, space_before=0, space_after=0, line_spacing=1.0):
    p.alignment = align
    p.line_spacing = line_spacing
    p.space_before = Pt(space_before)
    p.space_after = Pt(space_after)
    if bullet:
        pPr = p._p.get_or_add_pPr()
        pPr.set("marL", str(int(Inches(indent))))
        pPr.set("indent", str(-int(Inches(indent))))
        r = p.add_run()
        r.text = bullet + "  "
        style_run(r, size=size, color=bullet_color, bold=True, font=font, ea_font=ea_font)
    if isinstance(parts, str):
        parts = [(parts, {})]
    for text, ov in parts:
        r = p.add_run()
        r.text = text
        style_run(
            r,
            size=ov.get("size", size),
            color=ov.get("color", color),
            bold=ov.get("bold", bold),
            font=ov.get("font", font),
            ea_font=ov.get("ea_font", ea_font),
            italic=ov.get("italic", italic),
        )


def add_text(slide, x, y, w, h, text, size=14, color=INK, bold=False,
             font=FONT, ea_font=None, align=PP_ALIGN.LEFT, anchor=MSO_ANCHOR.TOP,
             margins=(0, 0, 0, 0), line_spacing=1.0, italic=False):
    tf = add_tf(slide, x, y, w, h, margins=margins, anchor=anchor, font=font, ea_font=ea_font)
    p_add(tf.paragraphs[0], [(text, {})], size=size, color=color, bold=bold,
          font=font, ea_font=ea_font, align=align, line_spacing=line_spacing, italic=italic)
    return tf


def add_para(tf, first, parts, **kwargs):
    p = tf.paragraphs[0] if first else tf.add_paragraph()
    p_add(p, parts, **kwargs)
    return p


def add_bullets(slide, x, y, w, h, items, size=14, color=INK, bullet="•",
                bullet_color=ORANGE, indent=0.26, space_after=8, line_spacing=1.15,
                anchor=MSO_ANCHOR.TOP, margins=(0, 0, 0, 0), font=FONT):
    tf = add_tf(slide, x, y, w, h, margins=margins, anchor=anchor, font=font)
    for i, item in enumerate(items):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p_add(p, item, size=size, color=color, bullet=bullet, bullet_color=bullet_color,
              indent=indent, space_after=space_after, line_spacing=line_spacing)
    return tf


def add_rect(slide, x, y, w, h, fill, line=None, radius=None, line_width=0.75, shape=None):
    if shape is None:
        shape = MSO_SHAPE.ROUNDED_RECTANGLE if radius is not None else MSO_SHAPE.RECTANGLE
    shp = slide.shapes.add_shape(shape, Inches(x), Inches(y), Inches(w), Inches(h))
    if radius is not None:
        try:
            shp.adjustments[0] = radius
        except Exception:
            pass
    if fill is None:
        shp.fill.background()
    else:
        shp.fill.solid()
        shp.fill.fore_color.rgb = fill
    if line is None:
        shp.line.fill.background()
    else:
        shp.line.color.rgb = line
        shp.line.width = Pt(line_width)
    shp.shadow.inherit = False
    # LibreOffice still honours the theme effectRef if <p:style> is left in
    # place, even with an empty <a:effectLst/>. Drop the style node entirely;
    # every fill/line/font is set explicitly on these shapes.
    style = shp._element.find(qn("p:style"))
    if style is not None:
        shp._element.remove(style)
    return shp


def add_card(slide, x, y, w, h, fill=CARD, line=BORDER, radius=0.045, line_width=0.8):
    return add_rect(slide, x, y, w, h, fill=fill, line=line, radius=radius, line_width=line_width)


def add_circle(slide, x, y, d, fill, line=None, line_width=1.0):
    return add_rect(slide, x, y, d, d, fill=fill, line=line, line_width=line_width, shape=MSO_SHAPE.OVAL)


def add_rule(slide, x, y, w, h, fill, radius=None):
    return add_rect(slide, x, y, w, h, fill=fill, line=None, radius=radius)


def add_pill(slide, x, y, text, fill=ORANGE_LIGHT, color=ORANGE_DARK, size=10.5,
             h=0.32, line=None, bold=True, w=None, pad=0.22):
    if w is None:
        # Rough text width estimate, good enough for short labels.
        est = 0
        for ch in text:
            est += size / 72.0 * (0.98 if ord(ch) > 127 else 0.56)
        w = est + pad
    shp = add_rect(slide, x, y, w, h, fill=fill, line=line, radius=0.5,
                   line_width=0.7, shape=MSO_SHAPE.ROUNDED_RECTANGLE)
    add_text(slide, x, y, w, h, text, size=size, color=color, bold=bold,
             align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
    return shp, w


def add_header(slide, kicker, title, kicker_color=ORANGE_DARK):
    add_text(slide, L, 0.32, 10.8, 0.26, kicker, size=10.3, color=kicker_color,
             bold=True)
    add_text(slide, L - 0.02, 0.55, 11.85, 0.62, title, size=25.5, color=NAVY, bold=True)
    add_rule(slide, L, 1.33, CW, 0.012, BORDER)
    add_rule(slide, L, 1.305, 0.62, 0.036, ORANGE)


def add_footer(slide, page, total=18, dark=False):
    col = RGBColor(0xA9, 0xBA, 0xCF) if dark else SUBTLE
    add_text(slide, L, 7.12, 7.8, 0.2, "位运算 × 博弈论  ·  蓝桥杯省赛", size=8.5, color=col)
    add_text(slide, R - 1.0, 7.12, 1.0, 0.2, f"{page:02d} / {total:02d}", size=8.5,
             color=col, align=PP_ALIGN.RIGHT, font=MONO)


def blank_slide(prs, dark=False):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    solid(slide, NAVY if dark else BG)
    return slide


# -----------------------------------------------------------------------------
# Code rendering
# -----------------------------------------------------------------------------
TOKEN_RE = re.compile(
    r'(?P<str>"(?:[^"\\]|\\.)*")'
    r'|(?P<kw>\b(?:int|long|while|for|if|else|return|const|vector|cout|cin|printf|puts|break|continue|void|bool|auto)\b)'
    r'|(?P<num>\b\d+\b)'
)


def add_code_block(slide, x, y, w, h, code, size=13, line_spacing=1.0, space_after=1.3,
                   pad_x=0.22, pad_y=0.16, wrap=False):
    add_card(slide, x, y, w, h, fill=CODE_BG, line=CODE_BG, radius=0.045)
    tf = add_tf(slide, x + pad_x, y + pad_y, w - 2 * pad_x, h - 2 * pad_y,
                margins=(0, 0, 0, 0), wrap=wrap, font=MONO, ea_font=FONT)
    lines = code.strip("\n").split("\n")
    for i, raw in enumerate(lines):
        line = raw.rstrip()
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = PP_ALIGN.LEFT
        p.line_spacing = line_spacing
        p.space_before = Pt(0)
        p.space_after = Pt(space_after)
        code_part, comment = line, ""
        if "//" in line:
            code_part, comment = line.split("//", 1)
            comment = "//" + comment
        # Add code tokens
        pos = 0
        for m in TOKEN_RE.finditer(code_part):
            if m.start() > pos:
                r = p.add_run()
                r.text = code_part[pos:m.start()]
                style_run(r, size=size, color=CODE_TEXT, font=MONO, ea_font=FONT)
            kind = m.lastgroup
            color = {"str": CODE_STR, "kw": CODE_KW, "num": CODE_NUM}[kind]
            r = p.add_run()
            r.text = m.group(0)
            style_run(r, size=size, color=color, font=MONO, ea_font=FONT)
            pos = m.end()
        if pos < len(code_part):
            r = p.add_run()
            r.text = code_part[pos:]
            style_run(r, size=size, color=CODE_TEXT, font=MONO, ea_font=FONT)
        if comment:
            r = p.add_run()
            r.text = comment
            style_run(r, size=size, color=CODE_COMMENT, font=MONO, ea_font=FONT)
        if not line:
            r = p.add_run()
            r.text = " "
            style_run(r, size=size, color=CODE_TEXT, font=MONO, ea_font=FONT)


# -----------------------------------------------------------------------------
# Content helpers
# -----------------------------------------------------------------------------


def bit_strip(slide, x, y, bits, box_w=0.5, box_h=0.62, gap=0.07,
              weights=None, positions=None, label_size=8.5, bit_size=19,
              ones_fill=NAVY, zero_fill=RGBColor(0xED, 0xF2, 0xF8),
              zero_color=RGBColor(0x91, 0x9E, 0xAD), highlight_index=None):
    cw = box_w + gap
    if weights is not None:
        for i, s in enumerate(weights):
            add_text(slide, x + i * cw, y - 0.22, box_w, 0.18, str(s), size=label_size,
                     color=SUBTLE, align=PP_ALIGN.CENTER)
    for i, b in enumerate(bits):
        bx = x + i * cw
        if i == highlight_index:
            fill, col = ORANGE, WHITE
        elif b == "1":
            fill, col = ones_fill, WHITE
        else:
            fill, col = zero_fill, zero_color
        add_rect(slide, bx, y, box_w, box_h, fill=fill, line=None, radius=0.12)
        add_text(slide, bx, y, box_w, box_h, b, size=bit_size, color=col, bold=(b == "1"),
                 align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE, font=MONO)
    if positions is not None:
        for i, s in enumerate(positions):
            add_text(slide, x + i * cw, y + box_h + 0.06, box_w, 0.17, str(s), size=7.5,
                     color=SUBTLE, align=PP_ALIGN.CENTER, font=MONO)


def add_stone_stack(slide, cx, bottom_y, n, stone_d=0.34, gap=0.055,
                    color=RGBColor(0x48, 0x74, 0xA7), top_color=RGBColor(0x74, 0x9C, 0xC8),
                    label=None, label_color=RGBColor(0xBF, 0xD1, 0xE6)):
    for i in range(n):
        cy = bottom_y - (i + 1) * stone_d - i * gap
        add_circle(slide, cx - stone_d / 2, cy, stone_d, top_color if i == n - 1 else color)
    if label is not None:
        add_text(slide, cx - 0.45, bottom_y + 0.14, 0.9, 0.35, label, size=19, color=label_color,
                 bold=True, align=PP_ALIGN.CENTER, font=MONO)


def section_label(slide, x, y, text, color=ORANGE_DARK, size=13, bold=True):
    add_text(slide, x, y, 7.0, 0.3, text, size=size, color=color, bold=bold)


# -----------------------------------------------------------------------------
# Deck
# -----------------------------------------------------------------------------
prs = Presentation()
prs.slide_width = Inches(SW)
prs.slide_height = Inches(SH)
TOTAL = 18
PAGES = {}

# =============================================================================
# 1. Cover
# =============================================================================
slide = blank_slide(prs, dark=True)
# faint binary rows
for yy, txt in [(0.28, "0101 1010 0110 1101 0011 1011 0100 1110 1001 0110")]:
    add_text(slide, 0.75, yy, 11.9, 0.3, txt, size=12, color=RGBColor(0x1B, 0x3B, 0x5D),
             font=MONO)
# left copy
add_rule(slide, 0.85, 1.56, 0.38, 0.055, ORANGE)
add_text(slide, 1.36, 1.44, 7.0, 0.32, "蓝桥杯省赛  ·  赛前专题分享", size=12.5,
         color=RGBColor(0xF6, 0xB4, 0x6B), bold=True)
add_text(slide, 0.82, 1.95, 7.2, 1.12, "位运算与博弈论", size=45, color=WHITE, bold=True)
add_text(slide, 0.86, 3.08, 7.0, 0.55, "从二进制位，到 Nim 的胜负", size=22,
         color=RGBColor(0xD7, 0xE4, 0xF3))
add_rule(slide, 0.86, 3.92, 0.95, 0.05, ORANGE)
add_text(slide, 0.86, 4.18, 7.0, 0.85,
         "把整数拆成位，把局面拆成堆；\n所有变化，最后都落在奇偶上。",
         size=17.5, color=RGBColor(0xAA, 0xC0, 0xD8), line_spacing=1.28)
# chips
chip_x = 0.86
for text, w in [("拆位", 0.78), ("压位", 0.78), ("Nim", 0.86)]:
    add_rect(slide, chip_x, 5.52, w, 0.38, fill=None, line=RGBColor(0x4C, 0x6B, 0x8E), radius=0.5)
    add_text(slide, chip_x, 5.52, w, 0.38, text, size=11, color=RGBColor(0xCF, 0xDF, 0xEF),
             align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE, font=MONO if text == "Nim" else FONT)
    chip_x += w + 0.16
add_text(slide, 0.86, 6.38, 7.4, 0.3, "面向蓝桥杯省赛参赛选手  ·  难度控制在洛谷绿题及以下",
         size=11.5, color=RGBColor(0x88, 0xA1, 0xBC))
# right emblem
cx, cy, d = 8.83, 1.76, 3.72
add_circle(slide, cx, cy, d, fill=None, line=RGBColor(0x31, 0x53, 0x77), line_width=1.2)
add_text(slide, cx, cy, d, d, "⊕", size=154, color=ORANGE, bold=True,
         align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
for txt, tx, ty, col in [("0", cx - 0.15, cy - 0.2, WHITE), ("1", cx + d - 0.22, cy + 0.18, RGBColor(0xF6, 0xB4, 0x6B)),
                         ("1", cx + d - 0.12, cy + d - 0.3, WHITE), ("0", cx + 0.18, cy + d - 0.18, RGBColor(0xF6, 0xB4, 0x6B))]:
    add_text(slide, tx, ty, 0.4, 0.4, txt, size=22, color=col, font=MONO, bold=True)
add_text(slide, cx - 0.35, 5.72, d + 0.7, 0.35, "a[1] ⊕ a[2] ⊕ … ⊕ a[n]", size=14,
         color=RGBColor(0xC7, 0xD8, 0xEA), align=PP_ALIGN.CENTER, font=MONO)
add_footer(slide, 1, TOTAL, dark=True)

# =============================================================================
# 2. Roadmap
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "开场 · 路线图", "先给结论：位运算就三件事")
cards = [
    ("01", "看一位", "六个运算 + 两个动作",
     ["x & (x-1)：删掉最低位的 1", "x & -x：只留下最低位的 1", "数 1、判奇偶、判 2 的幂"],
     "13 → 12 → 8 → 0"),
    ("02", "用一片", "mask 把状态压进整数",
     ["拆位：每个 bit 独立算贡献", "压位：m ≤ 20 时 mask 表示集合", "异或：前缀异或 + 消去律"],
     "1011₂ = {0, 1, 3}"),
    ("03", "判胜负", "把异或搬进博弈",
     ["必败态 / 必胜态", "Nim：异或和为 0 先手必败", "会找最高位，就会找第一步"],
     "1 ⊕ 2 ⊕ 3 = 0"),
]
for i, (num, title, sub, bullets, example) in enumerate(cards):
    x = L + i * 3.99
    add_card(slide, x, 1.58, 3.83, 3.72)
    add_text(slide, x + 0.25, 1.78, 1.0, 0.72, num, size=38, color=ORANGE, bold=True, font=MONO)
    add_rule(slide, x + 0.26, 2.5, 0.32, 0.035, ORANGE)
    add_text(slide, x + 0.25, 2.64, 3.35, 0.38, title, size=21, color=NAVY, bold=True)
    add_text(slide, x + 0.25, 3.06, 3.38, 0.3, sub, size=12.5, color=MUTED)
    add_bullets(slide, x + 0.25, 3.48, 3.37, 1.65, bullets, size=12.8,
                space_after=7, line_spacing=1.1, indent=0.22)
    add_rect(slide, x + 0.25, 4.82, 3.32, 0.42, fill=CARD_TINT, radius=0.12, line=None)
    add_text(slide, x + 0.25, 4.82, 3.32, 0.42, example, size=10.8 if i == 1 else 11.5,
             color=NAVY, font=MONO if i != 1 else FONT, align=PP_ALIGN.CENTER,
             anchor=MSO_ANCHOR.MIDDLE, bold=True)
# bottom banner
add_rect(slide, L, 5.58, CW, 0.88, fill=NAVY, radius=0.12)
add_pill(slide, L + 0.28, 5.82, "主线", fill=ORANGE, color=WHITE, w=0.76)
add_text(slide, L + 1.22, 5.75, 7.8, 0.55, "位与位独立；局面看奇偶。", size=17.5, color=WHITE, bold=True,
         anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, R - 2.95, 5.76, 2.7, 0.55, "难度：洛谷绿题及以下", size=12.5,
         color=RGBColor(0xC5, 0xD7, 0xEA), align=PP_ALIGN.RIGHT, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 2, TOTAL)

# =============================================================================
# 3. Bits
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "01 · 基础", "先把一个数拆开看")
# left card
add_card(slide, L, 1.56, 5.98, 3.48)
add_text(slide, L + 0.28, 1.76, 5.3, 0.3, "13 的二进制：每一位都有自己的权重",
         size=13, color=MUTED)
add_text(slide, L + 0.28, 2.05, 5.2, 0.42, "13 = 00001101₂ = 8 + 4 + 1", size=18.5,
         color=NAVY, bold=True)
bit_strip(slide, L + 0.35, 2.72, list("00001101"),
          weights=["128", "64", "32", "16", "8", "4", "2", "1"],
          positions=["b7", "b6", "b5", "b4", "b3", "b2", "b1", "b0"],
          box_w=0.58, box_h=0.7, gap=0.075, bit_size=20)
add_text(slide, L + 0.28, 4.28, 5.35, 0.55,
         "最高位决定大小，最低位决定奇偶；\n每一位都能被单独拿出来讨论。",
         size=12.5, color=MUTED, line_spacing=1.28)
# right why
add_text(slide, 7.0, 1.55, 5.4, 0.4, "为什么值得学？", size=18, color=NAVY, bold=True)
why = [
    ("快", "一次运算并行处理 30 位，常数小。", ORANGE),
    ("省", "一个 int 当 30 个 bool 用；m ≤ 20 时就能压状态。", BLUE),
    ("巧", "异或的消去律，常把 O(n²) 变成 O(n log V)。", GREEN),
]
for i, (ch, txt, col) in enumerate(why):
    yy = 2.08 + i * 1.12
    add_rect(slide, 7.0, yy, 0.62, 0.62, fill=RGBColor(0xF0, 0xF4, 0xF9), radius=0.14)
    add_text(slide, 7.0, yy, 0.62, 0.62, ch, size=22, color=col, bold=True,
             align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
    add_text(slide, 7.82, yy - 0.05, 4.5, 0.72, txt, size=14, color=INK, line_spacing=1.15,
             anchor=MSO_ANCHOR.MIDDLE)
    if i < 2:
        add_rule(slide, 7.0, yy + 0.89, 4.85, 0.008, RGBColor(0xE3, 0xEA, 0xF2))
# bottom note
add_rect(slide, L, 5.38, CW, 0.68, fill=CARD_TINT, radius=0.08, line=None)
add_text(slide, L + 0.3, 5.38, CW - 0.6, 0.68,
         "C++：int 通常 32 位（约 ±2.1×10⁹）；long long 64 位（约 ±9.2×10¹⁸）。",
         size=12.5, color=MUTED, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 3, TOTAL)

# =============================================================================
# 4. Operators and pitfalls
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "01 · 基础", "六个运算，别写错优先级")
# table data
rows = [
    ("&", "两位都为 1 才是 1", "6 & 3 = 2"),
    ("|", "有一位为 1 就是 1", "6 | 3 = 7"),
    ("^", "两位不同才是 1", "6 ^ 3 = 5"),
    ("~", "按位取反：~x = -x - 1", "~6 = -7"),
    ("<<", "左移，右边补 0", "6 << 1 = 12"),
    (">>", "右移，左边补 0（非负数）", "6 >> 1 = 3"),
]
tx, ty, tw = L, 1.57, 7.32
nrows, ncols = len(rows) + 1, 3
shape = slide.shapes.add_table(nrows, ncols, Inches(tx), Inches(ty), Inches(tw), Inches(0.5 + 0.5 * len(rows)))
table = shape.table
table.columns[0].width = Inches(0.82)
table.columns[1].width = Inches(3.1)
table.columns[2].width = Inches(3.4)
# remove banding; style by fill
table.first_row = True
table.horz_banding = False
# header
for j, text in enumerate(["符号", "规则", "例子"]):
    cell = table.cell(0, j)
    cell.fill.solid(); cell.fill.fore_color.rgb = NAVY
    cell.margin_left = Inches(0.12); cell.margin_right = Inches(0.08)
    cell.margin_top = Inches(0.04); cell.margin_bottom = Inches(0.04)
    cell.vertical_anchor = MSO_ANCHOR.MIDDLE
    tf = cell.text_frame
    tf.margin_left = Inches(0.12); tf.margin_top = Inches(0.02); tf.margin_bottom = Inches(0.02)
    p = tf.paragraphs[0]
    p.alignment = PP_ALIGN.LEFT if j > 0 else PP_ALIGN.CENTER
    r = p.add_run(); r.text = text
    style_run(r, size=13, color=WHITE, bold=True)
for i, (sym, rule, example) in enumerate(rows, start=1):
    vals = [sym, rule, example]
    fill = CARD if i % 2 == 1 else RGBColor(0xF1, 0xF5, 0xFA)
    for j, text in enumerate(vals):
        cell = table.cell(i, j)
        cell.fill.solid(); cell.fill.fore_color.rgb = fill
        cell.margin_left = Inches(0.12); cell.margin_right = Inches(0.08)
        cell.margin_top = Inches(0.02); cell.margin_bottom = Inches(0.02)
        cell.vertical_anchor = MSO_ANCHOR.MIDDLE
        tf = cell.text_frame
        tf.margin_left = Inches(0.12); tf.margin_top = Inches(0.02); tf.margin_bottom = Inches(0.02)
        p = tf.paragraphs[0]
        p.alignment = PP_ALIGN.CENTER if j == 0 else PP_ALIGN.LEFT
        r = p.add_run(); r.text = text
        if j == 0:
            style_run(r, size=20, color=ORANGE_DARK, bold=True, font=MONO)
        elif j == 2:
            style_run(r, size=12.5, color=NAVY, font=MONO)
        else:
            style_run(r, size=12.8, color=INK)
# row heights
for i in range(nrows):
    table.rows[i].height = Inches(0.5 if i == 0 else 0.47)
# right panel
add_card(slide, 8.18, 1.57, 4.45, 4.12, fill=CARD, line=BORDER)
add_text(slide, 8.44, 1.75, 3.9, 0.35, "三个必须记住的坑", size=16.5, color=NAVY, bold=True)
pitfalls = [
    ("01", "优先级", [("x & 1 == 0", {"font": MONO, "color": ORANGE_DARK, "bold": True}),
                    (" 实际会先算 ", {}), ("1 == 0", {"font": MONO, "color": ORANGE_DARK, "bold": True}),
                    ("；写成 ", {}), ("(x & 1) == 0", {"font": MONO, "color": NAVY, "bold": True}), ("。", {})]),
    ("02", "溢出", [("1 << 31", {"font": MONO, "color": ORANGE_DARK, "bold": True}),
                  (" 可能溢出；需要高位移位时写 ", {}),
                  ("1LL << k", {"font": MONO, "color": NAVY, "bold": True}), ("。", {})]),
    ("03", "负数", [("~x = -x - 1", {"font": MONO, "color": NAVY, "bold": True}),
                  ("；补码下负数位移、取反，先想清楚再写。", {})]),
]
for i, (num, head, parts) in enumerate(pitfalls):
    yy = 2.27 + i * 1.08
    if i > 0:
        add_rule(slide, 8.44, yy - 0.16, 3.92, 0.008, RGBColor(0xE2, 0xE9, 0xF2))
    add_text(slide, 8.44, yy, 0.45, 0.3, num, size=12, color=ORANGE, bold=True, font=MONO)
    add_text(slide, 8.88, yy - 0.015, 1.2, 0.3, head, size=12.5, color=NAVY, bold=True)
    # two-line body
    tf = add_tf(slide, 8.88, yy + 0.34, 3.45, 0.66, margins=(0, 0, 0, 0))
    p_add(tf.paragraphs[0], parts, size=12.2, color=INK, line_spacing=1.15)
# bottom callout
add_rect(slide, L, 5.98, CW, 0.58, fill=ORANGE_PALE, radius=0.07, line=None)
add_text(slide, L + 0.25, 5.98, CW - 0.5, 0.58,
         "口诀：优先级记不清就加括号；1 后面记得写 LL；^ 是异或，不是乘方。",
         size=12.5, color=ORANGE_DARK, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 4, TOTAL)

# =============================================================================
# 5. Lowbit tricks
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "01 · 基础", "两个套路，解决一半的位运算题")
# left card
add_card(slide, L, 1.55, 5.84, 4.28)
add_pill(slide, L + 0.28, 1.78, "删 1", fill=ORANGE_LIGHT, color=ORANGE_DARK)
add_text(slide, L + 0.28, 2.17, 5.2, 0.55, "x & (x - 1)", size=26, color=NAVY, bold=True, font=MONO)
add_text(slide, L + 0.28, 2.7, 5.2, 0.35, "把最低位的 1 变成 0，其余位不变", size=13, color=MUTED)
# 13 -> 12 bit strips
add_text(slide, L + 0.29, 3.2, 0.55, 0.36, "13", size=17, color=INK, bold=True, font=MONO)
bit_strip(slide, L + 0.84, 3.2, list("1101"), box_w=0.34, box_h=0.36, gap=0.035, bit_size=14,
          highlight_index=3)
add_text(slide, L + 2.35, 3.19, 0.32, 0.36, "→", size=18, color=SUBTLE, align=PP_ALIGN.CENTER)
add_text(slide, L + 2.78, 3.2, 0.55, 0.36, "12", size=17, color=INK, bold=True, font=MONO)
bit_strip(slide, L + 3.33, 3.2, list("1100"), box_w=0.34, box_h=0.36, gap=0.035, bit_size=14)
add_text(slide, L + 0.28, 3.72, 5.2, 0.32, "再重复：12 → 8 → 0；循环次数 = 1 的个数。", size=12.5, color=INK)
# power of two formula box
add_rect(slide, L + 0.28, 4.22, 5.25, 0.67, fill=CARD_TINT, radius=0.08, line=None)
add_text(slide, L + 0.45, 4.22, 5.0, 0.67, "判 2 的幂：x > 0 && (x & (x - 1)) == 0", size=12.8,
         color=NAVY, font=MONO, anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, L + 0.28, 5.17, 5.2, 0.3, "x = 0 要特判；空集不是 2 的幂。", size=11.5, color=MUTED)
# right card
add_card(slide, 6.79, 1.55, 5.84, 4.28)
add_pill(slide, 7.07, 1.78, "留 1", fill=BLUE_LIGHT, color=BLUE)
add_text(slide, 7.07, 2.17, 5.2, 0.55, "x & -x", size=26, color=NAVY, bold=True, font=MONO)
add_text(slide, 7.07, 2.7, 5.2, 0.35, "只留下最低位的 1，其余位全部清零", size=13, color=MUTED)
# 12 & -12 = 4
add_text(slide, 7.08, 3.2, 0.55, 0.36, "12", size=17, color=INK, bold=True, font=MONO)
bit_strip(slide, 7.63, 3.2, list("1100"), box_w=0.34, box_h=0.36, gap=0.035, bit_size=14,
          highlight_index=2)
add_text(slide, 9.15, 3.19, 0.36, 0.36, "→", size=18, color=SUBTLE, align=PP_ALIGN.CENTER)
bit_strip(slide, 9.55, 3.2, list("0100"), box_w=0.34, box_h=0.36, gap=0.035, bit_size=14,
          highlight_index=2)
add_text(slide, 11.18, 3.2, 0.65, 0.36, "= 4", size=16, color=ORANGE_DARK, bold=True, font=MONO)
add_text(slide, 7.07, 3.72, 5.2, 0.32, "例：12 & -12 = 4；结果是一个 2 的幂。", size=12.5, color=INK)
add_rect(slide, 7.07, 4.22, 5.28, 0.67, fill=CARD_TINT, radius=0.08, line=None)
add_text(slide, 7.22, 4.22, 5.0, 0.67, "用途：找最低位、二进制拆分、树状数组。", size=12.5,
         color=NAVY, anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, 7.07, 5.17, 5.3, 0.3, "取负 = 按位取反再加 1，所以最低位的 1 被保留。", size=11.5, color=MUTED)
# bottom callout
add_rect(slide, L, 6.02, CW, 0.55, fill=NAVY, radius=0.09, line=None)
add_text(slide, L + 0.28, 6.02, CW - 0.55, 0.55,
         "一句话：x & (x-1) 删 1，x & -x 留 1。看到 2 的幂，先想 x & (x-1)。",
         size=12.5, color=WHITE, bold=True, anchor=MSO_ANCHOR.MIDDLE, font=FONT)
add_footer(slide, 5, TOTAL)

# =============================================================================
# 6. Popcount
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "经典题 01 · AcWing 801 / LeetCode 191", "二进制中 1 的个数")
add_text(slide, L, 1.43, 11.8, 0.35, "给一个非负整数 x，输出它二进制表示中 1 的个数。", size=15.5, color=INK)
code1 = """
int countOnes(int x) {
    int cnt = 0;
    while (x) {
        x &= x - 1;  // 删掉最低位的 1
        cnt++;
    }
    return cnt;
}
"""
add_code_block(slide, L, 2.0, 6.35, 2.85, code1, size=16.2)
add_rect(slide, L, 5.07, 6.35, 0.63, fill=ORANGE_PALE, radius=0.08, line=None)
add_text(slide, L + 0.25, 5.07, 6.0, 0.63, "循环次数 = 1 的个数，而不是固定 32 次。", size=12.5,
         color=ORANGE_DARK, bold=True, anchor=MSO_ANCHOR.MIDDLE)
# right trace
add_card(slide, 7.35, 2.0, 5.28, 2.12)
add_text(slide, 7.6, 2.18, 4.8, 0.3, "走一遍 x = 13", size=13, color=MUTED)
trail = [("13", "1101"), ("12", "1100"), ("8", "1000"), ("0", "0000")]
for i, (num, bits) in enumerate(trail):
    xx = 7.65 + i * 1.19
    add_text(slide, xx, 2.55, 0.72, 0.45, num, size=22, color=NAVY, bold=True, font=MONO)
    add_text(slide, xx, 3.02, 0.78, 0.25, bits, size=10.5, color=SUBTLE, font=MONO)
    if i < 3:
        add_text(slide, xx + 0.72, 2.62, 0.34, 0.3, "→", size=17, color=ORANGE, bold=True)
add_text(slide, 7.6, 3.55, 4.8, 0.35, "3 次循环，正好 3 个 1。", size=12.5, color=INK)
# builtin card
add_card(slide, 7.35, 4.35, 5.28, 1.35, fill=CARD_TINT, line=None)
add_text(slide, 7.6, 4.5, 4.8, 0.28, "更省事：编译器内置函数", size=12, color=MUTED, bold=True)
add_text(slide, 7.6, 4.82, 4.85, 0.35, "__builtin_popcount(x)", size=14, color=NAVY, bold=True, font=MONO)
add_text(slide, 7.6, 5.18, 4.85, 0.3, "64 位用 __builtin_popcountll(x)", size=11.5, color=MUTED, font=MONO)
add_text(slide, 7.35, 5.9, 5.3, 0.3, "也可以 while(x) { cnt += x & 1; x >>= 1; }", size=11.5,
         color=MUTED, font=MONO)
add_footer(slide, 6, TOTAL)

# =============================================================================
# 7. XOR properties + single number
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "经典题 02 · LeetCode 136", "异或：把重复的消掉")
add_card(slide, L, 1.55, 5.84, 4.18)
add_text(slide, L + 0.28, 1.74, 5.0, 0.35, "四条性质", size=17, color=NAVY, bold=True)
props = [("a ⊕ a = 0", "重复消掉"), ("a ⊕ 0 = a", "0 是单位元"),
         ("a ⊕ b = b ⊕ a", "交换"), ("(a⊕b)⊕c = a⊕(b⊕c)", "结合")]
for i, (formula, note) in enumerate(props):
    col = i % 2
    row = i // 2
    xx = L + 0.26 + col * 2.7
    yy = 2.22 + row * 1.12
    add_rect(slide, xx, yy, 2.48, 0.92, fill=CARD_TINT, radius=0.1, line=None)
    add_text(slide, xx, yy + 0.1, 2.48, 0.36, formula, size=13.4 if i < 3 else 11.4,
             color=NAVY, bold=True,
             align=PP_ALIGN.CENTER, font=MONO)
    add_text(slide, xx, yy + 0.52, 2.48, 0.25, note, size=10.5, color=MUTED, align=PP_ALIGN.CENTER)
add_rect(slide, L + 0.28, 4.7, 5.25, 0.78, fill=ORANGE_LIGHT, radius=0.08, line=None)
add_text(slide, L + 0.43, 4.7, 4.98, 0.78, "逐位看：这一位上有奇数个 1，结果的这一位才是 1。",
         size=12.3, color=ORANGE_DARK, bold=True, anchor=MSO_ANCHOR.MIDDLE)
# right
add_card(slide, 6.79, 1.55, 5.84, 4.18)
add_text(slide, 7.07, 1.74, 5.2, 0.35, "只出现一次的数字", size=17, color=NAVY, bold=True)
add_text(slide, 7.07, 2.12, 5.2, 0.55, "其余数字都出现两次，找出只出现一次的那个。", size=12.5, color=MUTED)
add_text(slide, 7.07, 2.67, 5.15, 0.45, "2 ⊕ 2 ⊕ 1 ⊕ 3 ⊕ 3 = 1", size=17.5, color=NAVY, bold=True,
         align=PP_ALIGN.CENTER, font=MONO)
code2 = """
int ans = 0;
for (int x : a) ans ^= x;
return ans;
"""
add_code_block(slide, 7.03, 3.3, 5.33, 1.32, code2, size=14)
add_text(slide, 7.07, 4.85, 5.2, 0.55, "O(n) 时间，O(1) 额外空间；不需要哈希表。", size=12.3, color=INK)
# bottom bridge
add_rect(slide, L, 6.02, CW, 0.55, fill=NAVY, radius=0.09, line=None)
add_text(slide, L + 0.28, 6.02, CW - 0.55, 0.55,
         "这就是 Nim 的影子：两堆相同的石子先手必败——因为异或和是 0。",
         size=12.8, color=WHITE, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 7, TOTAL)

# =============================================================================
# 8. Lanqiao 2025 battery grouping
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "省赛真题 · P12156 · 2025 省 Java B · 洛谷橙", "异或和为 0，意味着什么？")
add_text(slide, L, 1.43, 11.8, 0.55,
         "N 个电池，分成两组（每组非空），使两组电池的异或和相等。T, N ≤ 1000。",
         size=15.2, color=INK)
# left statement/observation
add_card(slide, L, 2.03, 6.35, 3.78)
add_text(slide, L + 0.27, 2.21, 5.8, 0.3, "设两组的异或和为 X、Y", size=12, color=MUTED)
add_text(slide, L + 0.27, 2.52, 5.85, 0.45, "X = Y  ⇔  X ⊕ Y = 0  ⇔  全体异或和 = 0",
         size=16, color=NAVY, bold=True)
add_text(slide, L + 0.27, 3.18, 5.8, 0.85,
         "反过来：若全体异或和为 0，任取一个电池作第一组，\n其余作第二组，两组异或和都等于该电池。",
         size=12.8, color=INK, line_spacing=1.27)
add_rect(slide, L + 0.27, 4.23, 5.78, 0.66, fill=ORANGE_PALE, radius=0.08, line=None)
add_text(slide, L + 0.42, 4.23, 5.45, 0.66, "所以只需要判断：全体异或和是不是 0。", size=13, color=ORANGE_DARK,
         bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, L + 0.27, 5.1, 5.8, 0.4, "不需要枚举分组；每组数据 O(N)。", size=12, color=MUTED)
# right code
add_code_block(slide, 7.28, 2.03, 5.35, 2.9, """
while (T--) {
    int n; cin >> n;
    long long s = 0;
    for (int i = 0; i < n; i++) {
        long long x; cin >> x;
        s ^= x;
    }
    cout << (s == 0 ? "YES" : "NO") << '\\n';
}
""", size=13.2)
add_text(slide, 7.3, 5.05, 5.3, 0.6, "T 组数据，每组独立做一次。", size=11.5, color=MUTED)
add_text(slide, 7.3, 5.58, 5.3, 0.3, "N ≥ 2，保证两组都能非空。", size=11.5, color=MUTED)
# bottom note
add_rect(slide, L, 6.02, CW, 0.55, fill=NAVY, radius=0.09, line=None)
add_text(slide, L + 0.28, 6.02, CW - 0.55, 0.55,
         "这道题真正考的是异或的消去律：两个相等的异或值，合在一起就是 0。",
         size=12.6, color=WHITE, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 8, TOTAL)

# =============================================================================
# 9. Lanqiao 2023 xor sum
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "省赛真题 · P9236 · 2023 省 A · 洛谷绿", "按位算贡献")
add_text(slide, L, 1.42, 8.6, 0.35,
         "求所有子段的异或和之和。n ≤ 10⁵，A[i] ≤ 2²⁰。", size=15, color=INK)
add_text(slide, R - 2.3, 1.44, 2.3, 0.28, "O(n²) 不够 → O(31n)", size=11.5, color=ORANGE_DARK,
         bold=True, align=PP_ALIGN.RIGHT)
# step cards
add_card(slide, L, 1.93, 5.76, 1.57)
add_text(slide, L + 0.24, 2.04, 5.2, 0.3, "① 前缀异或", size=12.5, color=ORANGE_DARK, bold=True)
add_text(slide, L + 0.24, 2.34, 5.28, 0.62,
         "p[0] = 0，p[i] = A[1]⊕…⊕A[i]。\n[L,R] 的异或和 = p[R] ⊕ p[L-1]。", size=12.5, color=INK,
         line_spacing=1.25)
add_text(slide, L + 0.24, 3.05, 5.28, 0.28, "原问题 → 统计 p[0]…p[n] 中所有 (i<j) 对的异或和。",
         size=11.5, color=MUTED)
add_card(slide, 6.72, 1.93, 5.91, 1.57)
add_text(slide, 6.96, 2.04, 5.2, 0.3, "② 固定一位，数 0 和 1", size=12.5, color=ORANGE_DARK, bold=True)
add_text(slide, 6.96, 2.34, 5.4, 0.62,
         "在第 b 位，设 n+1 个前缀中有 c 个 1、n+1−c 个 0。\n只有 1 和 0 配对才贡献：c(n+1−c)·2^b。",
         size=12.5, color=INK, line_spacing=1.25)
add_text(slide, 6.96, 3.05, 5.4, 0.28, "Ans = Σ_b c_b · (n+1−c_b) · 2^b", size=12, color=NAVY,
         bold=True, font=MONO)
# code
add_code_block(slide, L, 3.6, 7.14, 2.82, """
int n; cin >> n;
long long pref = 0, ans = 0;
int cnt[31] = {};
for (int i = 0; i < n; i++) {
    int a; cin >> a;
    pref ^= a;
    for (int b = 0; b < 31; b++) cnt[b] += (pref >> b) & 1;
}
for (int b = 0; b < 31; b++)
    ans += 1LL * cnt[b] * (n + 1 - cnt[b]) * (1LL << b);
cout << ans << '\\n';
""", size=12.2, space_after=1.0)
# right notes
add_card(slide, 8.12, 3.6, 4.51, 2.82, fill=CARD_TINT, line=None)
add_text(slide, 8.35, 3.76, 3.95, 0.32, "三个细节", size=13, color=NAVY, bold=True)
notes = [
    "p[0] = 0 没有 1 位，所以计数时不用单独加它。",
    "为什么用 long long：答案最大约 10¹⁶。",
    "复杂度 O(31n)，空间 O(31)。",
]
add_bullets(slide, 8.35, 4.15, 3.98, 1.55, notes, size=11.8, space_after=6, line_spacing=1.14,
            bullet_color=ORANGE)
add_text(slide, 8.35, 5.66, 3.95, 0.3, "例：A = [1, 2, 3] → 10", size=11.5, color=ORANGE_DARK, bold=True)
add_text(slide, 8.35, 5.93, 3.95, 0.3, "拆位 + 前缀，是省赛的常用组合。", size=11.5, color=MUTED)
add_footer(slide, 9, TOTAL)

# =============================================================================
# 10. Bitmask and submasks
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "应用 01 · 位掩码", "把集合压成一个整数")
add_text(slide, L, 1.42, 11.8, 0.35,
         "m 个元素，用 m 位二进制表示「选 / 不选」。m ≤ 20 时，状态数 2²⁰ 可以接受。",
         size=15, color=INK)
# left mask card
add_card(slide, L, 1.95, 5.36, 2.3)
add_text(slide, L + 0.24, 2.02, 4.6, 0.3, "集合 {0, 1, 3}  →  mask = 1011₂ = 11", size=12,
         color=MUTED)
bit_strip(slide, L + 0.65, 2.7, list("1011"), weights=["2³", "2²", "2¹", "2⁰"],
          box_w=0.55, box_h=0.62, gap=0.08, bit_size=18)
add_text(slide, L + 0.25, 3.42, 4.95, 0.78,
         "并集 a|b  ·  交集 a&b  ·  判断 (mask >> i) & 1\n补集 ~a & FULL  ·  FULL = (1 << m) - 1",
         size=11.8, color=INK, line_spacing=1.35)
# right code
add_text(slide, 6.28, 1.92, 6.0, 0.3, "枚举 mask 的所有子集", size=12, color=MUTED, bold=True)
add_code_block(slide, 6.28, 2.26, 6.35, 1.4, """
for (int s = mask; ; s = (s - 1) & mask) {
    // 当前子集 s（包含 mask 本身和 0）
    if (s == 0) break;
}
""", size=12.6)
# bottom submasks card
add_card(slide, L, 4.52, 11.93, 1.63)
add_text(slide, L + 0.28, 4.68, 8.0, 0.3, "mask = 1011₂ 的子集枚举顺序", size=12.5, color=NAVY, bold=True)
subs = ["1011", "1010", "1001", "1000", "0011", "0010", "0001", "0000"]
for i, s in enumerate(subs):
    xx = L + 0.32 + i * 1.1
    add_rect(slide, xx, 5.08, 0.84, 0.38, fill=CARD_TINT if i not in (0, 7) else ORANGE_PALE, radius=0.15, line=None)
    add_text(slide, xx, 5.08, 0.84, 0.38, s, size=12, color=NAVY if i not in (0, 7) else ORANGE_DARK,
             bold=True, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE, font=MONO)
    if i < len(subs) - 1:
        add_text(slide, xx + 0.84, 5.1, 0.25, 0.32, "→", size=12, color=SUBTLE, align=PP_ALIGN.CENTER)
add_text(slide, L + 0.28, 5.63, 11.25, 0.3,
         "只写 for (int s = mask; s; s = (s - 1) & mask) 就会跳过空集。总子集数 2^m，所有 mask 的子集总数 3^m。",
         size=11.5, color=MUTED)
add_footer(slide, 10, TOTAL)

# =============================================================================
# 11. Candy state compression DP
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "省赛真题 · P8687 · 2019 省 A · 洛谷黄", "状压 DP：一包糖果一个 mask")
add_text(slide, L, 1.42, 11.8, 0.38,
         "N 包糖果，每包 K 颗、共 M 种口味；求最少买几包尝遍所有口味。N ≤ 100，M ≤ 20。",
         size=14.5, color=INK)
# left
add_text(slide, L, 1.94, 4.2, 0.3, "先把一包糖果压成 mask", size=12, color=MUTED, bold=True)
add_code_block(slide, L, 2.27, 4.32, 1.73, """
int mask = 0;
for (int j = 0; j < k; j++) {
    int t; cin >> t;
    mask |= 1 << (t - 1);
}
""", size=12.2)
add_card(slide, L, 4.2, 4.32, 1.63, fill=CARD_TINT, line=None)
bullets = [
    "dp[s]：集齐口味集合 s 的最少包数",
    "最终答案：dp[FULL]，FULL = (1<<m)-1",
    "到不了输出 -1；O(2^M·N)",
]
add_bullets(slide, L + 0.22, 4.33, 3.95, 1.4, bullets, size=11.7, space_after=4, line_spacing=1.1,
            bullet_color=ORANGE)
# right code
add_code_block(slide, R - 7.28, 1.94, 7.33, 3.9, """
const int INF = 1e9;
const int FULL = (1 << m) - 1;
vector<int> dp(1 << m, INF);
dp[0] = 0;
for (int s = 0; s <= FULL; s++) {
    if (dp[s] == INF) continue;
    for (int b : bag) {
        dp[s | b] = min(dp[s | b], dp[s] + 1);
    }
}
cout << (dp[FULL] == INF ? -1 : dp[FULL]) << '\\n';
""", size=13.2)
add_text(slide, 5.35, 5.98, 7.28, 0.3, "s|b 只会把位补上，不会清零，所以按 s 递增扫描即可。",
         size=11.5, color=MUTED)
add_footer(slide, 11, TOTAL)

# =============================================================================
# 12. Section divider
# =============================================================================
slide = blank_slide(prs, dark=True)
# faint rows
for yy, txt in [(0.32, "1011 0100 1110 0011 1001 0110 1101 0010")]:
    add_text(slide, 0.75, yy, 11.9, 0.3, txt, size=12, color=RGBColor(0x1B, 0x3B, 0x5D), font=MONO)
add_rule(slide, 0.85, 1.5, 0.38, 0.055, ORANGE)
add_text(slide, 1.36, 1.38, 7.0, 0.32, "PART 02  ·  NIM", size=12.5, color=RGBColor(0xF6, 0xB4, 0x6B), bold=True)
add_text(slide, 0.82, 1.95, 7.2, 0.9, "从异或到胜负", size=41, color=WHITE, bold=True)
add_text(slide, 0.86, 2.95, 7.0, 0.5, "当异或不再用来算数", size=21, color=RGBColor(0xD7, 0xE4, 0xF3))
add_rule(slide, 0.86, 3.72, 0.95, 0.05, ORANGE)
add_text(slide, 0.86, 4.02, 7.2, 0.85, "它开始决定——轮到谁，谁就输。", size=19,
         color=RGBColor(0xC5, 0xD8, 0xEC), line_spacing=1.3)
add_text(slide, 0.86, 5.32, 7.2, 0.32, "接下来：必败态  →  Nim 定理  →  第一步", size=12.5,
         color=RGBColor(0x8F, 0xAA, 0xC4))
# stone piles
for i, (n, cx) in enumerate([(3, 9.3), (4, 10.6), (5, 11.9)]):
    add_stone_stack(slide, cx, 4.34, n, stone_d=0.35, gap=0.05,
                    label=str(n))
add_text(slide, 8.78, 5.15, 4.2, 0.55, "3 ⊕ 4 ⊕ 5 = 2", size=22, color=WHITE, bold=True,
         align=PP_ALIGN.CENTER, font=MONO)
add_text(slide, 8.78, 5.7, 4.2, 0.35, "≠ 0  →  先手有必胜走法", size=13.5,
         color=RGBColor(0xF6, 0xB4, 0x6B), bold=True, align=PP_ALIGN.CENTER)
add_footer(slide, 12, TOTAL, dark=True)

# =============================================================================
# 13. Nim basics
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "02 · 博弈", "Nim：两堆相等，先手就输了")
add_rect(slide, L, 1.44, CW, 0.63, fill=CARD_TINT, radius=0.08, line=None)
add_text(slide, L + 0.25, 1.44, CW - 0.5, 0.63,
         "规则：n 堆石子；每次选一堆，拿走任意正数颗；不能动的人输。",
         size=14.5, color=INK, bold=True, anchor=MSO_ANCHOR.MIDDLE)
# left card
add_card(slide, L, 2.3, 5.75, 3.6)
add_text(slide, L + 0.28, 2.47, 5.2, 0.32, "两堆：后手镜像", size=16.5, color=NAVY, bold=True)
two_rows = [("(1, 1)", "败", "你拿多少，对手在另一堆拿多少"),
            ("(2, 2)", "败", "后手始终镜像，最后一手属于后手"),
            ("(1, 2)", "胜", "先手取成 (1, 1)"),
            ("(2, 3)", "胜", "先手取成 (2, 2)")]
for i, (pos, result, why) in enumerate(two_rows):
    yy = 2.95 + i * 0.65
    add_text(slide, L + 0.28, yy - 0.04, 0.8, 0.3, pos, size=12.5, color=NAVY, bold=True, font=MONO)
    col = GREEN if result == "败" else ORANGE_DARK
    add_pill(slide, L + 1.15, yy - 0.075, result, fill=GREEN_LIGHT if result == "败" else ORANGE_LIGHT,
             color=col, w=0.4, size=10.5, h=0.28)
    add_text(slide, L + 1.67, yy - 0.04, 3.8, 0.3, why, size=10.8, color=MUTED)
# right card
add_card(slide, 6.69, 2.3, 5.94, 3.6)
add_text(slide, 6.97, 2.47, 5.2, 0.32, "三堆 (1, 2, 3)：把每一位对齐", size=16.5, color=NAVY, bold=True)
# bit grid
grid_x, grid_y = 7.65, 2.95
add_text(slide, grid_x, grid_y - 0.12, 2.3, 0.25, "二进制", size=10, color=SUBTLE)
for j, head in enumerate(["2¹", "2⁰"]):
    add_text(slide, grid_x + 1.15 + j * 0.56, grid_y - 0.12, 0.54, 0.25, head, size=10,
             color=SUBTLE, align=PP_ALIGN.CENTER, font=MONO)
for i, (num, bits) in enumerate([("1", "01"), ("2", "10"), ("3", "11")]):
    yy = grid_y + 0.18 + i * 0.47
    add_text(slide, grid_x, yy, 0.95, 0.3, f"{num} =", size=12.5, color=INK, font=MONO)
    for j, b in enumerate(bits):
        c = ORANGE if b == "1" else RGBColor(0xB7, 0xC5, 0xD5)
        add_text(slide, grid_x + 1.15 + j * 0.56, yy, 0.54, 0.3, b, size=15, color=c, bold=(b == "1"),
                 align=PP_ALIGN.CENTER, font=MONO)
add_rule(slide, 7.65, 4.6, 2.2, 0.008, RGBColor(0xDF, 0xE7, 0xF0))
add_text(slide, 7.65, 4.72, 2.9, 0.3, "每一列：各有 2 个 1", size=11.2, color=MUTED)
add_text(slide, 9.92, 2.95, 2.35, 0.55, "1 ⊕ 2 ⊕ 3", size=17, color=NAVY, bold=True, font=MONO,
         align=PP_ALIGN.CENTER)
add_text(slide, 9.92, 3.5, 2.35, 0.5, "= 0", size=24, color=ORANGE_DARK, bold=True, font=MONO,
         align=PP_ALIGN.CENTER)
add_text(slide, 9.92, 4.1, 2.35, 0.45, "每一列都是偶数", size=11.5, color=GREEN, bold=True,
         align=PP_ALIGN.CENTER)
add_text(slide, 9.92, 4.55, 2.35, 0.45, "→ 猜它是必败态", size=11.5, color=MUTED, align=PP_ALIGN.CENTER)
# bottom bar
add_rect(slide, L, 6.08, CW, 0.52, fill=ORANGE_PALE, radius=0.07, line=None)
add_text(slide, L + 0.25, 6.08, CW - 0.5, 0.52,
         "必败态：无论怎么走都会输。   必胜态：存在一步走到必败态。",
         size=12.2, color=ORANGE_DARK, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 13, TOTAL)

# =============================================================================
# 14. Nim theorem and proof
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "02 · 定理", "核心结论：异或和为 0 ⇔ 先手必败")
# statement banner
add_rect(slide, L, 1.44, CW, 0.9, fill=NAVY, radius=0.1, line=None)
add_text(slide, L + 0.35, 1.44, 6.1, 0.9, "S = a[1] ⊕ a[2] ⊕ … ⊕ a[n]", size=20, color=WHITE, bold=True,
         anchor=MSO_ANCHOR.MIDDLE, font=MONO)
add_text(slide, R - 5.2, 1.44, 4.85, 0.9, "S = 0  ⇔  先手必败", size=20, color=RGBColor(0xF6, 0xB4, 0x6B),
         bold=True, align=PP_ALIGN.RIGHT, anchor=MSO_ANCHOR.MIDDLE)
proof = [
    ("1", "终点", "全为 0 时 S = 0，无路可走，轮到的人输。"),
    ("2", "从 S = 0 出发", "任意取一堆 a → b（b < a），新 S' = a ⊕ b ≠ 0。\n所以 0 态走一步，必然离开 0 态。"),
    ("3", "从 S ≠ 0 出发", "设 S 的最高位是第 k 位。某堆 a 的第 k 位为 1，取 b = a ⊕ S：\n高于 k 的位不变、第 k 位由 1 变 0，所以 b < a；新 S' = 0。"),
]
for i, (num, head, body) in enumerate(proof):
    yy = 2.56 + i * 1.1
    add_card(slide, L, yy, CW, 0.94, fill=CARD, line=BORDER)
    add_circle(slide, L + 0.24, yy + 0.19, 0.52, fill=ORANGE if i == 0 else CARD_TINT)
    add_text(slide, L + 0.24, yy + 0.19, 0.52, 0.52, num, size=16, color=WHITE if i == 0 else NAVY,
             bold=True, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE, font=MONO)
    add_text(slide, L + 1.0, yy + 0.16, 2.0, 0.3, head, size=13.2, color=NAVY, bold=True)
    add_text(slide, L + 3.0, yy + 0.13, 8.55, 0.68, body, size=12.35, color=INK, line_spacing=1.25)
add_rect(slide, L, 5.98, CW, 0.58, fill=GREEN_LIGHT, radius=0.08, line=None)
add_text(slide, L + 0.25, 5.98, CW - 0.5, 0.58,
         "局面有限，且每步石子严格减少：这两条足以刻画全部胜负。S = 0 必败，S ≠ 0 必胜。",
         size=12.2, color=GREEN, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, L, 6.73, CW, 0.25, "证明第 3 条时注意：S 的最高位以上全是 0；a ⊕ S 只把第 k 位清掉。",
         size=10.8, color=MUTED, align=PP_ALIGN.LEFT)
add_footer(slide, 14, TOTAL)

# =============================================================================
# 15. Winning move
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "02 · 第一步 · P2197 / P1247 · 洛谷绿", "先手必胜时，第一步怎么走？")
steps = [
    ("01", "算 S", "S = a[1] ⊕ … ⊕ a[n]"),
    ("02", "找最高位", "找 a[i] 的第 k 位 = 1"),
    ("03", "改这一堆", "a[i]' = a[i] ⊕ S < a[i]"),
]
for i, (num, title, formula) in enumerate(steps):
    x = L + i * 3.99
    add_card(slide, x, 1.44, 3.83, 1.07, fill=CARD, line=BORDER)
    add_text(slide, x + 0.2, 1.56, 0.43, 0.3, num, size=11, color=ORANGE, bold=True, font=MONO)
    add_text(slide, x + 0.66, 1.55, 2.9, 0.3, title, size=14, color=NAVY, bold=True)
    add_text(slide, x + 0.2, 1.93, 3.45, 0.35, formula, size=11.5, color=MUTED, font=MONO)
# example
add_card(slide, L, 2.77, 5.47, 2.95)
add_text(slide, L + 0.25, 2.94, 4.8, 0.3, "例：石子堆 3, 4, 5", size=13.5, color=NAVY, bold=True)
ex = [
    [("S = 3 ⊕ 4 ⊕ 5 = 2", {"font": MONO, "color": NAVY, "bold": True})],
    [("最高位是第 1 位；3 = 011₂ 的第 1 位为 1。", {})],
    [("3 ⊕ 2 = 1", {"font": MONO, "color": ORANGE_DARK, "bold": True}), ("，把 3 改成 1，拿掉 2 颗。", {})],
    [("新异或和：1 ⊕ 4 ⊕ 5 = 0", {"font": MONO, "color": GREEN, "bold": True})],
]
for i, parts in enumerate(ex):
    add_bullets(slide, L + 0.25, 3.32 + i * 0.53, 4.92, 0.5, [parts], size=12.5,
                bullet_color=ORANGE, indent=0.2, space_after=0, line_spacing=1.05)
add_text(slide, L + 0.25, 5.32, 4.85, 0.27, "至少有一堆满足 y < a[i]；循环里直接判断即可。",
         size=11.1, color=MUTED)
# code
add_code_block(slide, 6.55, 2.77, 6.08, 2.95, """
long long s = 0;
for (long long x : a) s ^= x;
if (s == 0) { puts("No"); return 0; }
puts("Yes");
for (int i = 0; i < n; i++) {
    long long y = a[i] ^ s;
    if (y < a[i]) {
        cout << i + 1 << ' ' << a[i] - y << '\\n';
        break;
    }
}
""", size=11.7)
add_rect(slide, L, 5.98, CW, 0.52, fill=NAVY, radius=0.08, line=None)
add_text(slide, L + 0.25, 5.98, CW - 0.5, 0.52,
         "P2197 只判断 Yes / No；P1247 要输出第一步，用同一套公式。",
         size=12.1, color=WHITE, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 15, TOTAL)

# =============================================================================
# 16. Optional Nim variants
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "02 · 选学（省赛不要求）", "再往前半步：Nim 的变体与识别")
variants = [
    ("反 Nim", "取走最后一颗的人输",
     ["非空堆全为 1：堆数为偶数 → 胜", "否则：按普通 Nim 的异或和判断", "最后一手要留神，不能只看 S"]),
    ("阶梯 Nim", "每次把若干颗从第 i 级移到第 i−1 级",
     ["移出地面等价于消失", "只看从下往上第 1、3、5…级的异或和", "偶数级只是缓冲，不进入最终判定"]),
    ("模型识别", "先看「一次能怎么动」",
     ["只能动一堆、拿走任意多 → 普通 Nim", "取最后一颗者输 → 先看是否全是 1", "只能相邻台阶移动 → 想一想阶梯 Nim"]),
]
for i, (title, sub, bullets) in enumerate(variants):
    x = L + i * 3.99
    add_card(slide, x, 1.62, 3.83, 3.6)
    add_text(slide, x + 0.25, 1.82, 3.2, 0.38, title, size=18.5, color=NAVY, bold=True)
    add_text(slide, x + 0.25, 2.26, 3.35, 0.55, sub, size=11.2, color=ORANGE_DARK, line_spacing=1.2)
    add_bullets(slide, x + 0.25, 3.0, 3.36, 1.95, bullets, size=11.8, space_after=8, line_spacing=1.18,
                indent=0.21)
extra = ["例：(1,1) 胜 · (1,1,1) 败", "偶数级只是缓冲区", "先判断，再套结论"]
for i, text in enumerate(extra):
    x = L + i * 3.99
    add_rect(slide, x + 0.25, 4.72, 3.33, 0.34, fill=CARD_TINT, radius=0.16, line=None)
    add_text(slide, x + 0.25, 4.72, 3.33, 0.34, text, size=10.3, color=NAVY, bold=True,
             align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
add_rect(slide, L, 5.55, CW, 0.55, fill=CARD_TINT, radius=0.08, line=None)
add_text(slide, L + 0.25, 5.55, CW - 0.5, 0.55,
         "先把普通 Nim 写熟：算 S → 看是否 0 → 非 0 时找最高位、改一堆。",
         size=12.3, color=NAVY, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 16, TOTAL)

# =============================================================================
# 17. Exam checklist
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "03 · 考场", "考场检查清单")
left_items = [
    "范围里有 m ≤ 20 吗？有 → 想 mask。",
    "有按位独立、异或吗？有 → 想拆位。",
    "1 后面写 LL，移位别超位宽。",
    "位运算和比较混写，先加括号。",
    "答案用 long long，多测清空；ctz(0) 不要调用。",
]
right_items = [
    "每次只能动一堆吗？不是 → 别硬套 Nim。",
    "取完者赢还是输？反 Nim 先看是否全是 1。",
    "S = 0 → 先手败；S ≠ 0 → 先手胜。",
    "要第一步：最高位 → 找那堆 → a[i] ⊕ S。",
    "先手胜也要给合法方案，别只输出 Yes。",
]
for col, (title, items, accent) in enumerate([
        ("写位运算时", left_items, ORANGE), ("做博弈时", right_items, BLUE)]):
    x = L + col * 6.09
    add_card(slide, x, 1.56, 5.84, 4.02)
    add_text(slide, x + 0.28, 1.75, 4.8, 0.35, title, size=17, color=NAVY, bold=True)
    add_rule(slide, x + 0.28, 2.17, 0.5, 0.04, accent)
    for i, item in enumerate(items):
        yy = 2.35 + i * 0.61
        add_text(slide, x + 0.28, yy, 0.34, 0.3, "✓", size=15, color=GREEN, bold=True)
        add_text(slide, x + 0.72, yy - 0.02, 4.82, 0.5, item, size=12.2, color=INK, line_spacing=1.1)
# bottom callout
add_rect(slide, L, 5.86, CW, 0.58, fill=NAVY, radius=0.08, line=None)
add_text(slide, L + 0.25, 5.86, CW - 0.5, 0.58,
         "写之前先问：这里能不能用位表示？这一局是不是 Nim？",
         size=12.5, color=WHITE, bold=True, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 17, TOTAL)

# =============================================================================
# 18. Practice and close
# =============================================================================
slide = blank_slide(prs)
add_header(slide, "03 · 练习 · 全部 ≤ 洛谷绿题", "课后把这几题过一遍")
problems = [
    ("P12156", "电池分组", "2025 省 Java B", "橙", "异或消去律", ORANGE_LIGHT, ORANGE_DARK),
    ("P9236", "异或和之和", "2023 省 A", "绿", "前缀异或 + 拆位", GREEN_LIGHT, GREEN),
    ("P8687", "糖果", "2019 省 A", "黄", "状压 DP", YELLOW_LIGHT, YELLOW),
    ("P2197", "Nim 游戏", "模板", "绿", "判断胜负", GREEN_LIGHT, GREEN),
    ("P1247", "取火柴游戏", "模板", "绿", "输出第一步", GREEN_LIGHT, GREEN),
    ("", "二进制中 1 的个数 / 只出现一次", "AcWing 801 / LeetCode 136", "入门", "热身", CARD_TINT, MUTED),
]
for i, (pid, name, source, diff, tag, bg, fg) in enumerate(problems):
    col = i % 2
    row = i // 2
    x = L + col * 6.09
    y = 1.52 + row * 1.23
    add_card(slide, x, y, 5.84, 1.09)
    add_pill(slide, x + 0.21, y + 0.2, diff, fill=bg, color=fg, size=9.5, h=0.27, w=0.46)
    title = (pid + "  " if pid else "") + name
    add_text(slide, x + 0.78, y + 0.14, 4.7, 0.3, title, size=14.2, color=NAVY,
             bold=True, font=MONO if pid else FONT)
    add_text(slide, x + 0.78, y + 0.49, 4.55, 0.3, source, size=10.5, color=MUTED)
    add_text(slide, x + 0.78, y + 0.76, 4.55, 0.25, tag, size=10.5, color=fg if fg != MUTED else MUTED,
             bold=True)
# closing bar
add_rect(slide, L, 5.62, CW, 0.92, fill=NAVY, radius=0.1, line=None)
add_text(slide, L + 0.35, 5.62, 7.6, 0.92, "位运算看独立，博弈看奇偶。", size=20, color=WHITE, bold=True,
         anchor=MSO_ANCHOR.MIDDLE)
add_text(slide, R - 3.05, 5.62, 2.7, 0.92, "谢谢 · 欢迎提问", size=13.5, color=RGBColor(0xF6, 0xB4, 0x6B),
         bold=True, align=PP_ALIGN.RIGHT, anchor=MSO_ANCHOR.MIDDLE)
add_footer(slide, 18, TOTAL)

# -----------------------------------------------------------------------------
# Speaker notes
# -----------------------------------------------------------------------------
notes = [
    """【0.5 min｜开场】
今天只有一条主线：把整数拆成二进制位，把游戏局面拆成一堆一堆的数，然后只盯“每一位上 1 的个数的奇偶”。前半场讲位运算的常用套路，后半场用异或和收口到 Nim。
题目都控制在洛谷绿题及以下，省赛够用，不碰线性基、SG 函数这些更后面的内容。
如果现场只有 25 分钟，可以跳过第 8、10、11、16 页，主线仍然是完整的。""",
    """【1.5 min｜路线图】
先给结论：位运算就三件事。
01 看一位：六个基本运算，外加 x&(x-1) 和 x&-x 两个动作；
02 用一片：把 0/1 压进 mask，用来表示集合、做拆位贡献；
03 判胜负：把逐位奇偶变成 Nim 的异或和。
用一句话记住：位与位独立，局面看奇偶。后面每一道题都会回到这句话。""",
    """【2 min｜二进制表示】
先让观众看 13=00001101。最高位决定大小，最低位决定奇偶，每一位都可以单独拿出来讨论。
为什么值得学？快：一次运算并行处理 30 位；省：一个 int 就是 30 个 bool，m≤20 时正好能做状态压缩；巧：异或的消去律可以把很多 O(n²) 的想法变成 O(n log V)。
顺便确认 C++ 的位宽：int 通常 32 位，long long 是 64 位，写答案和计数时别省。""",
    """【3 min｜六个运算与优先级】
按表过一遍即可，重点不是背符号，而是把“坑”讲透。
可视化例子：6=110，3=011，所以 6&3=010=2，6|3=111=7，6^3=101=5。
三个坑：
1) x & 1 == 0 会被解析成 x & (1 == 0)，结果恒为 0。位运算和比较混写时全部加括号。
2) 1 << 31 对 int 是溢出风险，高位移位用 1LL << k。
3) 取反和负数位移想清楚补码，不确定就避开负数位移；^ 不是乘方。
口诀：加括号、用 long long、^ 不是乘方。""",
    """【2.5 min｜删 1 和留 1】
x&(x-1) 每一步恰好删掉最低位的 1，所以 13(1101)→12(1100)→8(1000)→0，循环次数就是 1 的个数。
x&-x 只留下最低位的 1，12&-12=4。取负等于按位取反再加 1，最低位的 1 被保留下来。
别记反：一个是删 1，一个是留 1。
常用推论：x>0 && (x&(x-1))==0 判 2 的幂，x=0 要特判。""",
    """【2.5 min｜二进制中 1 的个数】
先自己走一遍 13 的例子，再对代码。循环次数不是固定 32，而是 1 的个数。
也可以用 while(x){cnt += x&1; x>>=1;}，或者直接 __builtin_popcount(x)；64 位必须用 __builtin_popcountll(x)。
现场提醒：算法题里先保证正确，再考虑 builtin；如果写 builtin，记得参数类型。""",
    """【2.5 min｜异或的四条性质和只出现一次的数字】
异或的核心是消去律：a⊕a=0，a⊕0=a，交换结合都成立。逐位看就是这一位上有奇数个 1，结果这一位才是 1。
例题：其余数字都出现两次，把所有数异或起来，成对的正好消掉，剩下只出现一次的数。O(n) 时间、O(1) 空间。
最后一句留悬念：两堆相同的石子也是“异或为 0”，下一部分就把这件事推广到 n 堆。""",
    """【2 min｜2025 省 Java B 电池分组】
题意：分成两个非空组，使两组异或和相等。
设两组异或和为 X、Y，则 X=Y ⇔ X⊕Y=0 ⇔ 全体异或和为 0。一定记住要说明反过来也成立：总和为 0 时，任取一个电池作第一组，其余作第二组，两组异或和都等于这个电池；N≥2 保证两组非空。
所以只要 O(N) 扫一遍异或和，不需要真的枚举分组。
这题是很好的“看见相等，先合起来看”的例子。""",
    """【4 min｜P9236 异或和之和】
这是本场最完整的一道省赛题，建议慢讲。
第一步：前缀异或。区间 [L,R] 的异或 = p[R]⊕p[L-1]，把问题变成 p0…pn 中所有 i<j 对的异或和。
第二步：拆位。固定第 b 位，若有 c 个前缀在这一位为 1、n+1-c 个为 0，只有 1 和 0 配对才让答案这一位为 1，所以贡献 c(n+1-c)·2^b。
细节：p0=0 没有 1 位，计数循环里不用单独加它，但总数仍然是 n+1；答案最大约 10^16，用 long long；复杂度 O(31n)。
可以拿 A=[1,2,3] 核对答案是 10。""",
    """【2 min｜mask 和子集枚举】
一个 bit 对应一个元素，选/不选就是 1/0。并集、交集、判断、补集都有对应位运算。
枚举子集的关键代码是 s=(s-1)&mask，它会把 mask 的所有子集都走到，包含 0；只要非空子集就写成 for(int s=mask; s; s=(s-1)&mask)。
观察枚举顺序：1011→1010→1001→1000→0011→0010→0001→0000，数字在下降，但始终是 mask 的子集。
这个循环会在后面的状压题里反复出现。""",
    """【4 min｜P8687 糖果】
M≤20 是题眼：口味集合可以压成 mask。
先读一包糖果，把每个口味 t 变成 1<<(t-1) 再 OR 起来；重复口味会自动去重。
dp[s] 表示集齐 s 的最少包数，初值 dp[0]=0，其余 INF。转移 dp[s|b] = min(dp[s|b], dp[s]+1)。因为 s|b 只会把位补上、不会清零，按 s 递增扫描即可，同一包重复拿也不会更优。
答案是 dp[FULL]，到不了输出 -1；复杂度 O(2^M·N)，最大约 10^8，C++ 能过，内存 4MB。""",
    """【0.5 min｜转场】
位运算部分到这里。接下来把异或从“算一个数”变成“判胜负”的工具。
如果两堆相等，后手照抄就能赢；如果三堆是 1,2,3，每一列 1 的个数都是偶数，异或和是 0。它是不是也必败？下一页证明。""",
    """【3 min｜两堆与三堆】
规则先说完整：每次只能动一堆，可以拿任意正数颗，不能不拿，拿不了的人输。
两堆：相等时后手镜像，先手在哪一堆拿多少，后手就在另一堆拿同样多，最后一手一定属于后手。不相等时先手把它取成相等。
三堆 (1,2,3)：把二进制对齐，2^1 列和 2^0 列都各有 2 个 1，都是偶数，所以异或和为 0。先猜它是必败态，下一页证明。
这里强调：三堆不能靠“照抄”直接看，必须按位看奇偶。""",
    """【4 min｜Nim 定理】
完整证明三条：
1) 终点：全 0，S=0，无路可走。
2) S=0 时，把 a 改成 b<a，新 S'=a⊕b≠0，所以 0 态只能走到非 0 态。
3) S≠0 时，设最高位为 k。这一位上 1 的个数是奇数，所以至少有一堆 a 的第 k 位是 1。取 b=a⊕S：高于 k 的位是 0，所以 a、b 的高位一样；第 k 位由 1 变 0，所以 b<a，是合法操作；新 S'=0。
局面有限、每步严格减少，因此 S=0 是必败态，S≠0 是必胜态。
常见追问：为什么不是看总和？因为每一步只改一堆，异或正好让“改一堆”对应“改一段前缀的奇偶”。""",
    """【3 min｜先手必胜时找第一步】
三步：
1) 算 S；
2) 找 S 的最高位第 k 位，找一堆 a_i 的第 k 位是 1；
3) 把这堆改成 a_i⊕S，拿掉 a_i-(a_i⊕S) 颗。
例 3,4,5：S=2，最高位是第 1 位；3=011 的第 1 位是 1；3⊕2=1，变成 1,4,5，异或和为 0。
代码里不用显式找最高位，直接判断 y=a[i]^s 是否小于 a[i]，第一个满足的就是要改的堆。
P2197 只问 Yes/No；P1247 要求输出第一步，用的就是这套。""",
    """【1.5 min｜选学：变体与模型识别】
这一页可以跳过，不影响省赛主线。
反 Nim：取最后一颗输。先看所有非空堆是不是都是 1；是的话按堆数奇偶判，否则仍按普通 Nim 的异或和判。
阶梯 Nim：每次从第 i 级移若干颗到第 i-1 级，只有奇数级进入异或和，偶数级只是缓冲。
模型识别：看到“一次能怎么动”，先判断是不是普通 Nim；不要把异或和硬套到所有博弈上。""",
    """【2 min｜检查清单】
左边是位运算常见错误：状态范围、移位溢出、优先级、long long、多测清空和 builtin 的 0 参数。
右边是博弈判断：规则是否只能动一堆、最后取完的人赢还是输、要不要输出第一步。
最后一句话：写之前先问，这里能不能用位表示？这一局是不是 Nim？""",
    """【1.5 min｜练习与收尾】
六道题，最高只到洛谷绿题。热身是 AcWing 801 / LeetCode 136；接着 P12156 和 P9236 是真题；P8687 练状压；P2197、P1247 练 Nim 和输出方案。
建议先独立做 20 分钟，再看题解；P1247 的输出格式要仔细看。
最后用一句话收束：位运算看独立，博弈看奇偶。谢谢，欢迎提问。""",
]

for i, slide in enumerate(prs.slides):
    if i < len(notes):
        slide.notes_slide.notes_text_frame.text = notes[i]

# Core properties
prs.core_properties.title = "位运算与博弈论：从二进制位到 Nim 的胜负"
prs.core_properties.subject = "蓝桥杯省赛备赛专题"
prs.core_properties.author = ""
prs.core_properties.comments = "18 slides, 16:9, speaker notes included."

out = "/Users/xulingexu/Desktop/my_acm/talks/位运算与博弈论/位运算与博弈论_蓝桥杯省赛.pptx"
prs.save(out)
print("Saved:", out)
print("Slides:", len(prs.slides))
