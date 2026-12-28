/*
* cocos2d for iPhone: http://www.cocos2d-iphone.org
*
* Copyright (c) 2011 Ricardo Quesada
* Copyright (c) 2012 Zynga Inc.
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in
* all copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
* THE SOFTWARE.
*/

const char* ccPositionTextureColor_noMVP_frag = R"(
#ifdef GL_ES
precision lowp float;
#endif

varying vec4 v_fragmentColor;
varying vec2 v_texCoord;

uniform float u_hue;
uniform float u_saturation;
uniform float u_brightness;
uniform float u_contrast;
uniform float u_sharpen;

vec3 rgbtohsv(vec3 rgb)
{
float R = rgb.x;
float G = rgb.y;
float B = rgb.z;
vec3 hsv;
float max1 = max(R, max(G, B));
float min1 = min(R, min(G, B));

if (R == max1)
{
if(max1 == min1)
{
hsv.x = 0.0;
}
else
{
hsv.x = (G - B) / (max1 - min1);
}

}
if (G == max1)
{
if(max1 == min1)
{
hsv.x = 2.0;
}
else
{
hsv.x = 2.0 + (B - R) / (max1 - min1);
}
}
if (B == max1)
{
if(max1 == min1)
{
hsv.x = 4.0;
}
else
{
hsv.x = 4.0 + (R - G) / (max1 - min1);
}
}
hsv.x = hsv.x * 60.0;
if (hsv.x < 0.0)
{
hsv.x = hsv.x + 360.0;
}
hsv.z = max1;
if(max1 == 0.0)
{
hsv.y = 0.0;
}
else
{
hsv.y = (max1 - min1) / max1;
}

return hsv;
}
vec3 hsvtorgb(vec3 hsv)
{
float R;
float G;
float B;
if (hsv.y == 0.0)
{
R = G = B = hsv.z;
}
else
{
hsv.x = hsv.x / 60.0;
int i = int(hsv.x);
float f = hsv.x - float(i);
float a = hsv.z * (1.0 - hsv.y);
float b = hsv.z * (1.0 - hsv.y * f);
float c = hsv.z * (1.0 - hsv.y * (1.0 - f));
if (i == 0)
{
R = hsv.z;
G = c;
B = a;
}
else if (i == 1)
{
R = b;
G = hsv.z;
B = a;
}
else if (i == 2)
{
R = a;
G = hsv.z;
B = c;
}
else if (i == 3)
{
R = a;
G = b;
B = hsv.z;
}
else if (i == 4)
{
R = c;
G = a;
B = hsv.z;
}
else
{
R = hsv.z;
G = a;
B = b;
}
}
return vec3(R, G, B);
}

void main()
{
vec4 pixColor = texture2D(CC_Texture0, v_texCoord);
vec3 hsv;
hsv.xyz = rgbtohsv(pixColor.xyz);
hsv.x += u_hue;
hsv.x = mod(hsv.x, 360.0);
hsv.y *= u_saturation;
hsv.z *= u_brightness;
vec3 f_color = hsvtorgb(hsv);
f_color = ((f_color - 0.5) * max(u_contrast + 1.0, 0.0)) + 0.5;
vec4 currentColor =v_fragmentColor * vec4(f_color, pixColor.a);
float scaleFactor =1.0;//给出最终求和时的加权因子(为调整亮度)
gl_FragColor =currentColor*scaleFactor; //进行亮度加权后将最终颜色传递给管线

/*
//给出卷积内核中各个元素对应像素相对于待处理像素的纹理坐标偏移量
	vec2 offset0=vec2(-1.0,-1.0); vec2 offset1=vec2(0.0,-1.0); vec2 offset2=vec2(1.0,-1.0);
	vec2 offset3=vec2(-1.0,0.0); vec2 offset4=vec2(0.0,0.0); vec2 offset5=vec2(1.0,0.0);
	vec2 offset6=vec2(-1.0,1.0); vec2 offset7=vec2(0.0,1.0); vec2 offset8=vec2(1.0,1.0); 
	float scaleFactor =1.0;//给出最终求和时的加权因子(为调整亮度)
	//卷积内核中各个位置的值
	float kernelValue0 = 0.0; float kernelValue1 = -1.0; float kernelValue2 = 0.0;
	float kernelValue3 = -1.0; float kernelValue4 = 5.0; float kernelValue5 = -1.0;
	float kernelValue6 = 0.0; float kernelValue7 = -1.0; float kernelValue8 = 0.0;
	vec4 sum;//最终的颜色和
	//获取卷积内核中各个元素对应像素的颜色值
	vec4 cTemp0,cTemp1,cTemp2,cTemp3,cTemp4,cTemp5,cTemp6,cTemp7,cTemp8;	
	cTemp0=texture2D(CC_Texture0, v_texCoord.st + offset0.xy/512.0);
	cTemp1=texture2D(CC_Texture0, v_texCoord.st + offset1.xy/512.0);
	cTemp2=texture2D(CC_Texture0, v_texCoord.st + offset2.xy/512.0);
	cTemp3=texture2D(CC_Texture0, v_texCoord.st + offset3.xy/512.0);
	cTemp4=texture2D(CC_Texture0, v_texCoord.st + offset4.xy/512.0);
	cTemp5=texture2D(CC_Texture0, v_texCoord.st + offset5.xy/512.0);
	cTemp6=texture2D(CC_Texture0, v_texCoord.st + offset6.xy/512.0);
	cTemp7=texture2D(CC_Texture0, v_texCoord.st + offset7.xy/512.0);
	cTemp8=texture2D(CC_Texture0, v_texCoord.st + offset8.xy/512.0);
	//颜色求和
	sum =kernelValue0*cTemp0+kernelValue1*cTemp1+kernelValue2*cTemp2+
		 kernelValue3*cTemp3+kernelValue4*cTemp4+kernelValue5*cTemp5+
	     kernelValue6*cTemp6+kernelValue7*cTemp7+kernelValue8*cTemp8; 
  	gl_FragColor = sum * scaleFactor; //进行亮度加权后将最终颜色传递给管线
	*/
if (u_sharpen>0.0)
{
vec4 color;
color[0]=0.0;color[1]=0.0;color[2]=0.0;color[3]=0.0;
int coreSize=3;
float kernel[9];
kernel[6]=0.0;kernel[7]=-1.0;kernel[8]=0.0;
kernel[3]=-1.0;kernel[4]=4.0;kernel[5]=-1.0;
kernel[0]=0.0;kernel[1]=-1.0;kernel[2]=0.0;
int index=0;
int x=0;
int y=0;
for(y = 0;y<coreSize;y++)
{
for(x=0;x<coreSize;x++)
{
vec2 offset=vec2(-1+x,-1+y);
vec4 currentColor=texture2D(CC_Texture0, v_texCoord.st+offset.xy/300.0);
color +=currentColor*kernel[index++];
}
}
gl_FragColor=color*u_sharpen+gl_FragColor;
}
}
)";