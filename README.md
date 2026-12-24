# Hill Parking Guard

Ready-to-deploy Netlify + GitHub package for **Hill Parking Guard**.

## Folder Structure
- `index.html` — main web app (renamed from `Hill_Parking_Guard.html`)
- `netlify.toml` — Netlify build & headers configuration
- `firmware/` — ESP32 Arduino sketches (`esp32_cam_stream.ino`, `radar_sensor_esp32.ino`)

## Deploy to Netlify via GitHub
1. Extract this zip and initialize a Git repo inside the folder:
   ```bash
   git init
   git add .
   git commit -m "Initial Hill Parking Guard deploy"
   git branch -M main
   git remote add origin https://github.com/<your-username>/hill-parking-guard.git
   git push -u origin main
   ```
2. On Netlify, click **Add new site** -> **Import an existing project** -> **GitHub**.
3. Select the `hill-parking-guard` repo.
4. Leave **Build command** blank and **Publish directory** as `.`, then click **Deploy site**.
