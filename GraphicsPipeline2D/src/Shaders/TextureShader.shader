#VERTEX
    #version 330
    in vec2 vPos;
    in vec3 vUvCoord;

    out vec3 uv; 
    void main()
    {
        gl_Position = vec4(vPos, 0, 1);
        uv = vUvCoord;
    }
#ENDVERTEX
#FRAGMENT
    #version 330
    
    uniform sampler2D MyTexture;
    uniform vec4 MyTexture_RedMask;
    uniform vec4 MyTexture_GreenMask;
    uniform vec4 MyTexture_BlueMask;
    uniform vec4 MyTexture_AlphaMask;

    uniform vec4 ShadeColor;

    in vec3 uv;
    out vec4 fragment;
    void main()
    {
        // TODO: Use -height to determine whether to flip texture based on differing orgin points
        
        vec4 color = texture(MyTexture, uv.xy);
        fragment = 
            (color.r * MyTexture_RedMask
            + color.g * MyTexture_GreenMask 
            + color.b * MyTexture_BlueMask 
            + color.a * MyTexture_AlphaMask)/ 256.0f * vec4(ShadeColor);
    }
#ENDFRAGMENT