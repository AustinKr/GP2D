/* #PROPERTIES
// TODO: Maybe make a registry of all shader properties (this would require a lot of work making functions for every type of property)
// The cpp code would take this and automatically register the properties which would be updated when needed to use the stored value associated with the property
vec4 ShaderColor (1,1,1,1), // This has a defualt value
vec2 builtin_Time,

#ENDPROPERTIES */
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

    uniform vec4 ShadeColor;
    uniform vec2 builtin_Time;

    in vec3 uv;
    out vec4 fragment;
    void main()
    {
        fragment = vec4(sin(builtin_Time.x) + 1, cos(builtin_Time.x * 3) + 1, sin(builtin_Time.x * 2 + 3.14 / 4.0) + 1, 1) * ShadeColor;
        
        vec3 lightSource = vec3(1, 1, 1); // in relative space or uv coordinates
        float shading = dot(lightSource, uv);
        fragment *= shading;
    }
#ENDFRAGMENT