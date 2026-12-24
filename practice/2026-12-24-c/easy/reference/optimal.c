int exclusive_ids(const int *a,int n,const int *b,int m,int *out){
    int i=0,j=0,k=0;
    while(i<n || j<m){
        int x; int in_a=0,in_b=0;
        if(j==m || (i<n && a[i]<b[j])) x=a[i]; else x=b[j];
        while(i<n && a[i]==x){++i;in_a=1;}
        while(j<m && b[j]==x){++j;in_b=1;}
        if(in_a!=in_b) out[k++]=x;
    }
    return k;
}
