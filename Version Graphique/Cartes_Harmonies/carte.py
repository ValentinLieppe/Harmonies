from PIL import Image

img = Image.open("animalCards.png")

w, h = img.size

cols = 10
rows = 5

card_w = w // cols
card_h = h // rows

for r in range(rows):
    for c in range(cols):
        crop = img.crop((
            c * card_w,
            r * card_h,
            (c + 1) * card_w,
            (r + 1) * card_h
        ))

        crop.save(f"card_{r}_{c}.png")
