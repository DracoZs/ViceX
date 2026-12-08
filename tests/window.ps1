# Drives a test window the way a click would, for tests/setup_integration.mjs:
# finds it by class, then sends it the mouse messages for a click at (X, Y)
# in DIPs (scaled by the window's DPI), or captures it to a PNG.
#   powershell -File tests/window.ps1 -Action click -Class ViceX.Setup -X 539 -Y 451
#   powershell -File tests/window.ps1 -Action shot -Class ViceX.Setup -Out shot.png
param(
  [Parameter(Mandatory)] [ValidateSet("click", "shot", "exists")] [string] $Action,
  [Parameter(Mandatory)] [string] $Class,
  [string] $Out = "",
  [int] $X = 0,
  [int] $Y = 0
)
Add-Type -ReferencedAssemblies System.Drawing @"
using System;
using System.Drawing;
using System.Runtime.InteropServices;
public static class TestWindow {
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern IntPtr FindWindow(string c, string t);
  [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr h, IntPtr dc, uint f);
  [DllImport("user32.dll")] static extern uint GetDpiForWindow(IntPtr h);
  [DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  struct RECT { public int L, T, R, B; }
  public static void Shot(IntPtr h, string file) {
    RECT r; GetClientRect(h, out r);
    using (var bmp = new Bitmap(r.R - r.L, r.B - r.T)) {
      using (var g = Graphics.FromImage(bmp)) {
        IntPtr dc = g.GetHdc();
        PrintWindow(h, dc, 3);
        g.ReleaseHdc(dc);
      }
      bmp.Save(file, System.Drawing.Imaging.ImageFormat.Png);
    }
  }
  public static void Click(IntPtr h, int x, int y) {
    float s = GetDpiForWindow(h) / 96f;
    IntPtr l = (IntPtr)((((int)(y * s)) << 16) | (((int)(x * s)) & 0xFFFF));
    SendMessage(h, 0x0200, IntPtr.Zero, l);
    System.Threading.Thread.Sleep(100);
    SendMessage(h, 0x0201, (IntPtr)1, l);
    System.Threading.Thread.Sleep(50);
    SendMessage(h, 0x0202, IntPtr.Zero, l);
  }
}
"@
$h = [TestWindow]::FindWindow($Class, [NullString]::Value)
if ($h -eq [IntPtr]::Zero) { Write-Output "no-window"; exit 1 }
switch ($Action) {
  "exists" { Write-Output "window" }
  "shot" { [TestWindow]::Shot($h, $Out); Write-Output "shot" }
  "click" { [TestWindow]::Click($h, $X, $Y); Write-Output "clicked" }
}
