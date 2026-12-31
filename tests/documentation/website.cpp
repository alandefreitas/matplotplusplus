// The code of docs/src/contributor/documentation/website.md
struct line {
    // --8<-- [start:comment]
    /** Set the width of the line

        The value is the gnuplot linewidth of the line element. The
        figure is redrawn.

        @param line_width Width of the line (default 0.5)
        @return Reference to this object, so calls can be chained
    */
    line &line_width(float line_width);
    // --8<-- [end:comment]

    float width{0.5f};
};

line &line::line_width(float line_width) {
    width = line_width;
    return *this;
}

int main() {
    line l;
    l.line_width(2.f);
    return l.width == 2.f ? 0 : 1;
}
