using System.Drawing.Drawing2D;

namespace Catherine.AssetSetup;

sealed partial class SetupWindow
{
    void InitializeTheme(Control header, Control content)
    {
        DoubleBuffered = true;
        BackColor = Color.FromArgb(250, 245, 240);
        using var stream = typeof(SetupWindow).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Paper")!;
        using var image = Image.FromStream(stream);
        BackgroundImage = new Bitmap(image);
        BackgroundImageLayout = ImageLayout.Stretch;
        foreach (Control control in new Control[] { layout, header, content, buttons, heading, logo, stage, detail, methodChoices, containerInputs })
            control.BackColor = Color.Transparent;
        foreach (var label in containerLabels) label.BackColor = Color.Transparent;
        ForeColor = Color.FromArgb(25, 23, 25);
        FormClosed += (_, _) => { var paper = BackgroundImage; BackgroundImage = null; paper?.Dispose(); };
    }
}

// Keep these as actual buttons: Enter/Space, Tab, automation and screen readers
// continue to use the same controls as the original setup wizard.
sealed class CatherineChoiceButton : Button
{
    readonly Bitmap brushStroke;
    float highlight;
    bool hovered;
    [System.ComponentModel.DefaultValue("")]
    public string Description { get; init; } = "";
    [System.ComponentModel.DefaultValue(false)]
    public bool Folder { get; init; }
    internal float Highlight => highlight;

    public CatherineChoiceButton()
    {
        SetStyle(ControlStyles.UserPaint | ControlStyles.AllPaintingInWmPaint | ControlStyles.OptimizedDoubleBuffer | ControlStyles.SupportsTransparentBackColor, true);
        using var stream = typeof(SetupWindow).Assembly.GetManifestResourceStream("Catherine.AssetSetup.Brush")!;
        using var image = Image.FromStream(stream);
        brushStroke = new Bitmap(image);
        BackColor = Color.Transparent;
        FlatStyle = FlatStyle.Flat;
        FlatAppearance.BorderSize = 0;
        Cursor = Cursors.Hand;
    }

    void RefreshHighlight() { float next = hovered || Focused && ShowFocusCues ? 1 : 0; if(next != highlight) { highlight = next; Invalidate(); } }
    protected override void OnMouseEnter(EventArgs e) { base.OnMouseEnter(e); hovered = true; RefreshHighlight(); }
    protected override void OnMouseLeave(EventArgs e) { base.OnMouseLeave(e); hovered = false; RefreshHighlight(); }
    protected override void OnGotFocus(EventArgs e) { base.OnGotFocus(e); RefreshHighlight(); }
    protected override void OnLostFocus(EventArgs e) { base.OnLostFocus(e); RefreshHighlight(); }
    protected override void OnChangeUICues(UICuesEventArgs e) { base.OnChangeUICues(e); RefreshHighlight(); }
    protected override void OnVisibleChanged(EventArgs e) { base.OnVisibleChanged(e); if(!Visible) { hovered = false; highlight = 0; } }

    protected override void OnPaint(PaintEventArgs e)
    {
        var g = e.Graphics;
        g.SmoothingMode = SmoothingMode.AntiAlias;
        float scale = DeviceDpi / 96f;
        float cx = Width / 2f, top = Math.Max(2, Height * .07f);
        using var ink = new Pen(ForeColor, 3.5f * scale) { LineJoin = LineJoin.Round, StartCap = LineCap.Round, EndCap = LineCap.Round };
        float icon = Math.Min(68 * scale, Height * .26f);
        if (Folder)
        {
            float x = cx - icon * .65f, y = top;
            g.DrawLines(ink, new PointF[] { new(x, y + icon * .85f), new(x, y), new(x + icon * .38f, y), new(x + icon * .55f, y + icon * .17f), new(x + icon * 1.23f, y + icon * .17f), new(x + icon * 1.23f, y + icon * .35f) });
            g.DrawPolygon(ink, new PointF[] { new(x, y + icon * .9f), new(x + icon * .18f, y + icon * .3f), new(x + icon * 1.4f, y + icon * .3f), new(x + icon * 1.22f, y + icon * .9f) });
        }
        else
        {
            float x = cx - icon * .42f, y = top;
            g.DrawPolygon(ink, new PointF[] { new(x, y), new(x + icon * .64f, y), new(x + icon * .86f, y + icon * .22f), new(x + icon * .86f, y + icon), new(x, y + icon) });
            for (int i = 0; i < 5; ++i) g.DrawRectangle(ink, x + (i * .14f + .1f) * icon, y + icon * .78f, icon * .1f, icon * .22f);
        }
        var box = new RectangleF(10 * scale, Height * .43f, Width - 20 * scale, Math.Min(60 * scale, Height * .25f));
        using (var attributes = new System.Drawing.Imaging.ImageAttributes())
        {
            if(highlight == 0) attributes.SetColorMatrix(new System.Drawing.Imaging.ColorMatrix(new float[][] { new[]{.2126f,.2126f,.2126f,0,0},new[]{.7152f,.7152f,.7152f,0,0},new[]{.0722f,.0722f,.0722f,0,0},new[]{0f,0,0,1,0},new[]{0f,0,0,0,1} }));
            var destination = Rectangle.Round(RectangleF.Inflate(box, 8 * scale, 5 * scale));
            g.DrawImage(brushStroke, destination, 0, 130, 2172, 465, GraphicsUnit.Pixel, attributes);
        }
        int value = 255;
        using var titleFont = new Font(Font.FontFamily, Font.Size * 1.45f, FontStyle.Bold);
        TextRenderer.DrawText(g, Text, titleFont, Rectangle.Round(box), Color.FromArgb(value, value, value), TextFormatFlags.HorizontalCenter | TextFormatFlags.VerticalCenter | TextFormatFlags.SingleLine | TextFormatFlags.NoPrefix);
        var caption = new Rectangle((int)(8 * scale), (int)(box.Bottom + 15 * scale), Width - (int)(16 * scale), Math.Max(1, Height - (int)(box.Bottom + 15 * scale)));
        TextRenderer.DrawText(g, Description, Font, caption, ForeColor, TextFormatFlags.HorizontalCenter | TextFormatFlags.Top | TextFormatFlags.WordBreak | TextFormatFlags.NoPrefix);

    }

    protected override void Dispose(bool disposing) { if (disposing) { brushStroke.Dispose(); } base.Dispose(disposing); }
}

sealed class MethodChoicePanel : Panel
{
    public MethodChoicePanel() { DoubleBuffered = true; BackColor = Color.Transparent; }
    protected override void OnLayout(LayoutEventArgs e)
    {
        base.OnLayout(e);
        if (Controls.Count != 2) return;
        int gap = LogicalToDeviceUnits(40), width = Math.Max(1, (ClientSize.Width - gap) / 2);
        Controls[0].Bounds = new(0, 0, width, ClientSize.Height);
        Controls[1].Bounds = new(width + gap, 0, width, ClientSize.Height);
    }
    protected override void OnPaint(PaintEventArgs e)
    {
        base.OnPaint(e);
        e.Graphics.SmoothingMode = SmoothingMode.AntiAlias;
        float x = Width / 2f, h = Height;
        using var brush = new SolidBrush(Color.FromArgb(245, 0, 116));
        e.Graphics.FillPolygon(brush, new PointF[] { new(x + 15, h * .08f), new(x + 8, h * .32f), new(x + 11, h * .29f), new(x - 13, h * .94f), new(x - 5, h * .51f), new(x - 9, h * .56f) });
    }
}
