
#ifdef GL_ES                                        
precision highp float;                              
#endif
uniform sampler2D CC_Texture0;
varying vec2 v_texCoord;
varying vec4 v_fragmentColor;
uniform vec4 u_effectColor;     //描边颜色
//uniform float u_line_size;	//描边偏移大小
uniform vec2 textureSize;       //纹理大小（宽和高），为了计算周围各点的纹理坐标，必须传入它，因为纹理坐标范围是0~1

uniform vec3 outlineColor;      //描边颜色
uniform float outlineSize;      //描边宽度，以像素为单位
// 判断在这个角度上距离为outlineSize那一点是不是透明
float getIsStrokeWithAngel(float angel)
{
    float stroke=0.0;
	//float outlineSize=2.0;
    float rad=angel*0.01745329252;
    vec2  unit=1.0/textureSize.xy;
    vec2  offset=vec2(outlineSize*cos(rad)*unit.x,outlineSize*sin(rad)*unit.y);
    float a=texture2D(CC_Texture0,v_texCoord+offset).a;
	//我把alpha值大于0.5都视为不透明，小于0.5都视为透明
    if (a>0.0)
    {
	 stroke=1.0;
    }
   return stroke;
}

void main() {
    vec4 myC = texture2D(CC_Texture0, v_texCoord); // 正在处理的这个像素点的颜色
	if (myC.a >= 0.5) // 不透明，不管，直接返回
    {
        gl_FragColor = v_fragmentColor * myC;
        return;
    }
	//vec3 outlineColor=vec3(1.0,0.0,0.0);   // 描边颜色
    //在安卓某些机型（如小米4）会直接崩溃，查找资料发现OpenGL es并不是很支持循环，while和for都不要用
    float strokeCount = 0.0;
    strokeCount += getIsStrokeWithAngel(0.0);
    strokeCount += getIsStrokeWithAngel(30.0);
    strokeCount += getIsStrokeWithAngel(60.0);
    strokeCount += getIsStrokeWithAngel(90.0);
    strokeCount += getIsStrokeWithAngel(120.0);
    strokeCount += getIsStrokeWithAngel(150.0);
    strokeCount += getIsStrokeWithAngel(180.0);
    strokeCount += getIsStrokeWithAngel(210.0);
    strokeCount += getIsStrokeWithAngel(240.0);
    strokeCount += getIsStrokeWithAngel(270.0);
    strokeCount += getIsStrokeWithAngel(300.0);
    strokeCount += getIsStrokeWithAngel(330.0);

    if (strokeCount>0.0) // 四周围至少有一个点是不透明的，这个点要设成描边颜色
    {
        myC.rgb=outlineColor;
        myC.a = 1.0;
    }

    gl_FragColor = v_fragmentColor * myC;
	
	//vec4 texColor = texture2D(CC_Texture0, v_texCoord);
	//float c = texColor.w;
	//取c和0.0的最大值 然后取和0.5最小值,等于是取中间值
	//clamp(x, float minVal,float maxVal) minval 的值必须比 maxVal 小。
    //float alpha =clamp(c, 0.0, 0.5) * 2.0;
    //float color =(clamp(c, 0.5, 1.0) - 0.5) * 2.0;
    //gl_FragColor.xyz =(v_fragmentColor.xyz + u_effectColor.xyz)*color;
    //gl_FragColor.w = alpha;
    //gl_FragColor *= v_fragmentColor.w;
    //gl_FragColor *= v_fragmentColor.w;
}